#!/usr/bin/env python3
"""File changes in tasks: create, seek, sync, lock, resize, rename, rename_new, unlink
mkdir and rmdir.

Builds tests/files/probe.kn with ./kern and runs scripts of file
operations through it and through Python's os module, each in its own
fresh directory. Results, errors and the final directory trees must match.
Most scripts are random. Also checks the build policy and
examples/save.kn. Pass a seed count to run more. Use --arm for QEMU.
"""
import argparse
import errno
import fcntl
import os
import random
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KERN = ROOT / "kern"
TARGET = []
RUNNER = []
CAPACITY = 8200
failures = []


def check(name, actual, expected):
    if actual != expected:
        failures.append(f"{name}: expected {expected!r}, got {actual!r}")


def build(source, out, *flags):
    return subprocess.run([KERN, "--json", "build", source, *flags, *TARGET, "-o", out],
                          capture_output=True, text=True, timeout=60)


def hexed(data):
    return data.hex() if data else "-"


class Model:
    """The same operations through Python's os module."""

    def __init__(self):
        self.fds = {}
        self.readonly = set()

    def path(self, raw):
        if not raw or b"\0" in raw:
            raise OSError(errno.EINVAL, "path")
        if len(raw) > 4095:
            raise OSError(errno.ENAMETOOLONG, "path")
        return raw

    def span(self, number):
        if number < 0 or number > 0x7fffffff:
            raise OSError(errno.EBADF, "descriptor")

    def fd(self, number):
        self.span(number)
        if number not in self.fds:
            raise OSError(errno.EBADF, "descriptor")
        return self.fds[number]

    def adopt(self, real):
        number = 3
        while number in self.fds:
            number += 1
        self.fds[number] = real
        return number

    def create(self, raw, how, perm):
        if how < 0 or how > 7 or perm < 0 or perm > 0o777:
            raise OSError(errno.EINVAL, "create")
        flags = os.O_RDWR | os.O_CLOEXEC | os.O_NOFOLLOW
        flags |= [0, os.O_CREAT, os.O_CREAT | os.O_EXCL, os.O_CREAT | os.O_TRUNC][how & 3]
        if how & 4:
            flags |= os.O_APPEND
        return self.adopt(os.open(self.path(raw), flags, perm))

    def open(self, raw):
        number = self.adopt(os.open(self.path(raw), os.O_RDONLY | os.O_CLOEXEC))
        self.readonly.add(number)
        return number

    def seek(self, number, offset, whence):
        self.span(number)
        if whence < 0 or whence > 2:
            raise OSError(errno.EINVAL, "whence")
        return os.lseek(self.fd(number), offset, whence)

    def sync(self, number):
        os.fsync(self.fd(number))
        return 0

    def lock(self, number, how):
        self.span(number)
        if how < 0 or how > 6 or how & 3 == 3:
            raise OSError(errno.EINVAL, "lock")
        real = self.fd(number)
        operation = [fcntl.LOCK_UN, fcntl.LOCK_SH, fcntl.LOCK_EX][how & 3]
        if how & 4:
            operation |= fcntl.LOCK_NB
        fcntl.flock(real, operation)
        return 0

    def resize(self, number, size):
        self.span(number)
        if size < 0:
            raise OSError(errno.EINVAL, "size")
        os.ftruncate(self.fd(number), size)
        return 0

    def rename(self, a, b):
        os.rename(self.path(a), self.path(b))
        return 0

    def unlink(self, raw):
        os.unlink(self.path(raw))
        return 0

    def rmdir(self, raw):
        os.rmdir(self.path(raw))
        return 0

    def mkdir(self, raw, perm):
        if perm < 0 or perm > 0o777:
            raise OSError(errno.EINVAL, "mkdir")
        os.mkdir(self.path(raw), perm)
        return 0

    def write(self, number, data):
        real = self.fd(number)
        view = memoryview(data)
        while view:
            view = view[os.write(real, view):]
        return len(data)

    def read(self, number, count):
        data = os.read(self.fd(number), count)
        return f"{len(data)} {data.hex()}"

    def close(self, number):
        real = self.fd(number)
        del self.fds[number]
        self.readonly.discard(number)
        os.close(real)
        return 0

    def run(self, op, args):
        try:
            return str(getattr(self, op)(*args))
        except OSError as e:
            return str(-e.errno)

    def finish(self):
        for real in self.fds.values():
            os.close(real)


def line(op, args):
    letter = {"create": "c", "open": "o", "seek": "s", "sync": "y", "lock": "l",
              "resize": "r", "rename": "n", "unlink": "u", "rmdir": "d", "mkdir": "m",
              "write": "w", "read": "g", "close": "x"}[op]
    words = [hexed(a) if isinstance(a, bytes) else str(a) for a in args]
    if op == "write":
        words = [str(args[0]), hexed(args[1])]
    return " ".join([letter, *words])


def tree(base):
    found = {}
    for top, dirs, files in os.walk(base):
        for name in dirs + files:
            full = os.path.join(top, name)
            info = os.lstat(full)
            key = os.path.relpath(full, base)
            if os.path.islink(full):
                found[key] = ("link", os.readlink(full))
            elif os.path.isdir(full):
                found[key] = ("dir", info.st_mode & 0o777)
            else:
                found[key] = ("file", info.st_mode & 0o777, Path(full).read_bytes())
    return found


def setup(base):
    os.symlink("a", os.path.join(base, "s"))
    Path(base, "ro").write_bytes(b"read only\n")
    os.mkdir(os.path.join(base, "full"))
    Path(base, "full", "x").write_bytes(b"x")


def compare(probe, name, plan, count=None):
    """Run plan (a list of steps, or a function of the model that gives the
    next step) through Python first, then the same steps through the probe."""
    with tempfile.TemporaryDirectory() as kern_dir, tempfile.TemporaryDirectory() as py_dir:
        setup(kern_dir)
        setup(py_dir)
        cwd = os.getcwd()
        model = Model()
        steps = []
        want = []
        try:
            os.chdir(py_dir)
            for i in range(len(plan) if count is None else count):
                step = plan[i] if count is None else plan(model)
                steps.append(step)
                want.append(model.run(*step))
        finally:
            model.finish()
            os.chdir(cwd)
        script = "".join(line(op, args) + "\n" for op, args in steps)
        r = subprocess.run([*RUNNER, probe], input=script.encode(), cwd=kern_dir,
                           capture_output=True, timeout=60)
        got = r.stdout.decode().splitlines()
        if r.returncode != 0:
            failures.append(f"{name}: probe exited {r.returncode}: {r.stderr.decode()}")
            return
        for i, (g, w) in enumerate(zip(got, want)):
            if g != w:
                failures.append(f"{name}: step {i} {line(*steps[i])}: kern {g}, python {w}")
                return
        check(f"{name} result count", len(got), len(want))
        check(f"{name} tree", tree(kern_dir), tree(py_dir))


NAMES = [b"a", b"b", b"c", b"d", b"d/x", b"d/y", b"a/x", b"s", b"ro", b"full",
         b"full/x", b"missing/x", b"", b"a\0b", b"x" * 256, b"y" * 4096,
         b"./b", b"d/../c"]


GOOD = [b"a", b"b", b"c", b"d", b"d/x", b"s", b"ro", b"full", b"full/x", b"missing/x"]
BAD_FDS = [40, -1, 2**31]


def stepper(rng):
    """Random steps that never write to a closed or read-only descriptor and
    never wait for a lock."""
    def step(model):
        open_fds = sorted(model.fds)
        writable = [n for n in open_fds if n not in model.readonly]
        fd = rng.choice(open_fds) if open_fds and rng.random() < 0.9 else rng.choice(BAD_FDS)
        roll = rng.random()
        if roll < 0.2:
            how = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 1, 5, 8, -1])
            perm = rng.choice([0o600, 0o644, 0o400, 0o777, 0o1000, -1])
            return ("create", [rng.choice(NAMES), how, perm])
        if roll < 0.25:
            return ("open", [rng.choice(GOOD)])
        if roll < 0.38 and writable:
            data = bytes(rng.randrange(256) for _ in range(rng.choice([0, 1, 5, 300])))
            return ("write", [rng.choice(writable), data])
        if roll < 0.48:
            return ("read", [fd, rng.choice([0, 1, 7, 512])])
        if roll < 0.56:
            return ("seek", [fd, rng.choice([0, 1, 3, -1, 100]), rng.choice([0, 1, 2, 3, -1])])
        if roll < 0.62:
            return ("resize", [fd, rng.choice([0, 2, 10, 5000, -1])])
        if roll < 0.66:
            return ("sync", [fd])
        if roll < 0.72:
            return ("lock", [fd, rng.choice([0, 4, 5, 6, 3, 7, -1])])
        if roll < 0.8:
            return ("rename", [rng.choice(NAMES), rng.choice(NAMES)])
        if roll < 0.86:
            return ("unlink", [rng.choice(NAMES)])
        if roll < 0.89:
            return ("rmdir", [rng.choice(NAMES)])
        if roll < 0.92:
            return ("mkdir", [rng.choice(NAMES), rng.choice([0o700, 0o755, 0o1000, -1])])
        return ("close", [fd])
    return step


def fixed_cases(probe):
    compare(probe, "write and read back", [
        ("create", [b"a", 2, 0o600]), ("write", [3, b"hello"]), ("seek", [3, 0, 0]),
        ("read", [3, 16]), ("resize", [3, 2]), ("seek", [3, 0, 2]), ("sync", [3]),
        ("close", [3]), ("open", [b"a"]), ("read", [3, 16])])
    compare(probe, "wide offsets and descriptor truncation", [
        ("create", [b"wide", 2, 0o600]), ("seek", [3, 2**32 + 73, 0]),
        ("seek", [3, -(2**32), 1]), ("seek", [3, 0, 1]),
        ("seek", [2**32 + 3, 0, 0]), ("lock", [2**32 + 3, 6]),
        ("resize", [2**32 + 3, 1]), ("sync", [2**32 + 3]), ("close", [3])])
    compare(probe, "append after reading", [
        ("create", [b"log", 5, 0o600]), ("write", [3, b"one\n"]), ("seek", [3, 0, 0]),
        ("read", [3, 2]), ("write", [3, b"two\n"]), ("seek", [3, 0, 0]), ("read", [3, 64])])
    compare(probe, "replace by rename", [
        ("create", [b"t", 1, 0o600]), ("write", [3, b"old"]), ("close", [3]),
        ("create", [b"t.new", 2, 0o600]), ("write", [3, b"new"]), ("sync", [3]),
        ("close", [3]), ("rename", [b"t.new", b"t"]), ("open", [b"t"]), ("read", [3, 8])])
    compare(probe, "exclusive and emptying creation", [
        ("create", [b"e", 2, 0o640]), ("create", [b"e", 2, 0o640]), ("write", [3, b"abc"]),
        ("create", [b"e", 3, 0o600]), ("read", [4, 8]), ("create", [b"e", 0, 0]),
        ("create", [b"nope", 0, 0o600])])
    compare(probe, "links and directories", [
        ("create", [b"s", 1, 0o600]), ("create", [b"full", 1, 0o600]), ("mkdir", [b"full", 0o700]),
        ("mkdir", [b"m", 0o750]), ("create", [b"m/f", 2, 0o600]), ("unlink", [b"m"]),
        ("rmdir", [b"m"]), ("rmdir", [b"m/f"]), ("rmdir", [b"s"]),
        ("mkdir", [b"empty", 0o700]), ("rmdir", [b"empty"]), ("rmdir", [b"empty"]),
        ("rmdir", [b""]), ("rmdir", [b"bad\0name"]), ("rmdir", [b"x" * 4096]),
        ("unlink", [b"m/f"]), ("rename", [b"m", b"full"]), ("rename", [b"missing", b"z"])])
    compare(probe, "locks on two descriptors", [
        ("create", [b"k", 1, 0o600]), ("create", [b"k", 0, 0o600]), ("lock", [3, 6]),
        ("lock", [4, 6]), ("lock", [4, 5]), ("lock", [3, 0]), ("lock", [4, 6]),
        ("lock", [3, 5]), ("lock", [4, 1]), ("lock", [3, 3]), ("lock", [3, 7])])
    compare(probe, "path guards", [
        ("create", [b"", 1, 0o600]), ("create", [b"a\0b", 1, 0o600]),
        ("create", [b"y" * 4095, 1, 0o600]), ("create", [b"y" * 4096, 1, 0o600]),
        ("mkdir", [b"", 0o700]), ("unlink", [b"y" * 5000]), ("rename", [b"", b"a"]),
        ("rename", [b"a", b"y" * 4096])])
    compare(probe, "descriptor guards", [
        ("sync", [40]), ("sync", [-1]), ("sync", [2**31]), ("seek", [40, 0, 0]),
        ("resize", [40, 0]), ("lock", [40, 1]), ("lock", [-5, 1]), ("seek", [40, 0, 5]),
        ("resize", [40, -1]), ("lock", [40, 9]), ("close", [40])])


def policy_cases(probe_source, tmp):
    out = os.path.join(tmp, "p")
    r = build(probe_source, out, "--io")
    check("needs --files", (r.returncode != 0, "--files" in r.stdout + r.stderr), (True, True))
    plain = os.path.join(tmp, "plain.kn")
    Path(plain).write_text("task {\n  proc main() {\n    try sync(1) else { return 1; }\n    return 0;\n  }\n}\n")
    r = build(plain, out, "--io")
    check("sync needs only --io", r.returncode, 0)
    r = build(plain, out, "--io", "--files")
    check("unused --files", r.returncode != 0, True)
    r = build(probe_source, out, "--io", "--files", "--files")
    check("repeated --files", r.returncode != 0, True)
    r = build(probe_source, out, "--files")
    check("--files without --io", r.returncode != 0, True)
    Path(plain).write_text("task { buf p[8]; proc main() { try rmdir(p, 1) else { return 1; } return 0; } }")
    check("rmdir needs --files", build(plain, out, "--io").returncode != 0, True)
    check("rmdir enabled", build(plain, out, "--io", "--files").returncode, 0)
    bound = os.path.join(tmp, "bound.kn")
    Path(bound).write_text("task {\n  proc main() {\n    try let r = sync(1) else { return 1; }\n    return r;\n  }\n}\n")
    check("sync binds nothing", build(bound, out, "--io").returncode != 0, True)
    unbound = os.path.join(tmp, "unbound.kn")
    Path(unbound).write_text("task {\n  buf p[8];\n  proc main() {\n    try create(p, 1, 1, 384) else { return 1; }\n    return 0;\n  }\n}\n")
    check("create needs a binding", build(unbound, out, "--io", "--files").returncode != 0, True)


def example_cases(tmp):
    saver = os.path.join(tmp, "save")
    r = build(str(ROOT / "examples" / "save.kn"), saver, "--io", "--files")
    if r.returncode != 0:
        failures.append(f"save example: {r.stdout} {r.stderr}")
        return
    with tempfile.TemporaryDirectory() as work:
        Path(work, "doc").write_bytes(b"old\n")
        data = bytes(range(256)) * 700
        r = subprocess.run([*RUNNER, saver, "doc"], input=data, cwd=work, capture_output=True, timeout=30)
        check("save replaces", (r.returncode, Path(work, "doc").read_bytes() == data,
                                sorted(os.listdir(work))), (0, True, ["doc"]))
        os.mkdir(os.path.join(work, "doc.tmp"))
        r = subprocess.run([*RUNNER, saver, "doc"], input=b"lost", cwd=work, capture_output=True, timeout=30)
        check("save keeps the old file", (r.returncode, Path(work, "doc").read_bytes() == data),
              (errno.EISDIR, True))


def manual_case(tmp):
    section = (ROOT / "docs" / "tasks.md").read_text().split("## File changes\n", 1)[1]
    source = os.path.join(tmp, "notes.kn")
    Path(source).write_text(section.split("```metal\n", 1)[1].split("```", 1)[0])
    notes = os.path.join(tmp, "notes")
    r = build(source, notes, "--io", "--files")
    if r.returncode != 0:
        failures.append(f"manual: {r.stdout} {r.stderr}")
        return
    with tempfile.TemporaryDirectory() as work:
        for text in (b"one\n", b"two\n"):
            subprocess.run([*RUNNER, notes], input=text, cwd=work, check=True, timeout=30)
        made = Path(work, "notes")
        check("manual appends", (made.read_bytes(), made.stat().st_mode & 0o077), (b"one\ntwo\n", 0))


def file_marks(tmp):
    """Compare path and open-file metadata, including same-size rewrites."""
    folder = Path(tmp) / "marks"
    folder.mkdir()
    source = folder / "mark.kn"
    source.write_text("""task {
  buf path[4096];
  words stamp[13];
  words short_[11];
  proc emit_mark(){
    var i=0;
    while i<12 { number(1,stamp[i]); byte(1,32); i=i+1; }
    if stamp[12]!=123 { fail("overrun"); }
    byte(1,10);
    return 0;
  }
  proc bad_fd(){
    try fdmark(-1,stamp) else { return errno(); }
    return 0;
  }
  proc small_path(n){
    try filemark(path,n,short_) else { return errno(); }
    return 0;
  }
  proc small_fd(fd){
    try fdmark(fd,short_) else { return errno(); }
    return 0;
  }
  proc main(){
    let n=arg(1,path);
    stamp[12]=123;
    try let uid_=realuid() else { return 71; }
    number(1,uid_); byte(1,10);
    if bad_fd()!=9 { return 72; }
    if small_path(n)!=22 { return 73; }
    try filemark(path,n,stamp) else { return errno(); }
    emit_mark();
    try let fd=openplain(path,n) else { return errno(); }
    if small_fd(fd)!=22 { return 74; }
    try fdmark(fd,stamp) else { return 75; }
    emit_mark();
    close(fd);
    return 0;
  }
}
""")
    def line(st):
        words = (st.st_mode, st.st_nlink, st.st_uid, st.st_gid, st.st_size,
                 st.st_mtime_ns // 10**9, st.st_ino, os.major(st.st_dev), os.minor(st.st_dev),
                 st.st_mtime_ns % 10**9, st.st_ctime_ns // 10**9, st.st_ctime_ns % 10**9)
        return (" ".join(map(str, words)) + " \n").encode()

    file = folder / "source"
    file.write_bytes(b"one")
    link = folder / "link"
    link.symlink_to(file)
    fifo = folder / "fifo"
    os.mkfifo(fifo)
    binary = folder / "probe"
    for flags in ((), ("--opt",)):
        build(source, binary, "--io", *flags).check_returncode()
        for path in (file, link, fifo, folder, file):
            expected = line(path.lstat())
            result = subprocess.run([*RUNNER, binary, path], capture_output=True, timeout=3)
            link_only = path == link
            check(f"mark status {path.name}", result.returncode, errno.ELOOP if link_only else 0)
            check(f"file marks {path.name}", result.stdout,
                  f"{os.getuid()}\n".encode() + expected * (1 if link_only else 2))
            if path == file:
                old = file.stat()
                file.write_bytes(b"two")
                os.utime(file, ns=(old.st_atime_ns, old.st_mtime_ns))


def publication_cases(tmp):
    """The only successful publisher must have installed its own complete file."""
    folder = Path(tmp) / "publication"
    folder.mkdir()
    source = folder / "publish.kn"
    source.write_text("""task {
  buf from_path[4096];
  buf to_path[4096];
  buf gate[1];
  proc main() {
    let n=arg(1,from_path);
    let m=arg(2,to_path);
    if argc()==4 {
      byte(1,1);
      if read(0,gate,0,1)!=1 { return 127; }
    }
    try rename_new(from_path,n,to_path,m) else { return errno(); }
    return 0;
  }
}
""")
    binary = folder / "publish"
    denied = build(source, binary, "--io")
    check("rename_new requires --files", (denied.returncode != 0, "E09" in denied.stdout+denied.stderr),
          (True, True))

    def move(a, b, expected):
        result = subprocess.run([*RUNNER, binary, a, b], capture_output=True, timeout=5)
        check(f"rename_new {str(b)[:32]}", (result.returncode, result.stdout, result.stderr),
              (expected, b"", b""))

    for index, flags in enumerate(((), ("--opt",))):
        build(source, binary, "--io", "--files", *flags).check_returncode()
        work = folder / str(index)
        work.mkdir()
        src, dst = work / "source", work / "result"
        move(src, dst, errno.ENOENT)
        src.write_bytes(b"original")
        ino = src.stat().st_ino
        move(src, "", errno.EINVAL)
        move("", dst, errno.EINVAL)
        move(src, "x"*4096, errno.ENAMETOOLONG)
        move("x"*4096, dst, errno.ENAMETOOLONG)
        move(src, dst, 0)
        check("renamed source", (src.exists(), dst.stat().st_ino), (False, ino))
        src.write_bytes(b"replacement")
        move(src, dst, errno.EEXIST)
        move(src, src, errno.EEXIST)
        move(src, work, errno.EEXIST)
        for target in (dst, work / "missing"):
            link = work / "link"
            link.symlink_to(target)
            move(src, link, errno.EEXIST)
            check("unchanged link", link.readlink(), target)
            link.unlink()
        check("unchanged files", (src.read_bytes(), dst.read_bytes()), (b"replacement", b"original"))
        link = work / "source-link"
        link.symlink_to(dst)
        moved = work / "moved-link"
        move(link, moved, 0)
        check("move link itself", (link.is_symlink(), moved.readlink()), (False, dst))
        for round_ in range(4):
            race_publish(binary, work, round_)


def race_publish(binary, work, round_):
    import select
    paths = [work / f"candidate-{round_}-{n}" for n in range(8)]
    data = [bytes([n])*65536 for n in range(len(paths))]
    dst = work / f"winner-{round_}"
    children = []
    read_fd, write_fd = os.pipe()
    try:
        for path, content in zip(paths, data):
            path.write_bytes(content)
            children.append(subprocess.Popen([*RUNNER, binary, path, dst, "wait"],
                                              stdin=read_fd, stdout=subprocess.PIPE))
        for child in children:
            if not select.select([child.stdout], [], [], 5)[0] or child.stdout.read(1) != b"\x01":
                raise RuntimeError("publication worker failed to start")
        os.write(write_fd, b"+"*len(paths))
        codes = [child.wait(timeout=5) for child in children]
        check("one winner", sorted(codes), [0]+[errno.EEXIST]*(len(paths)-1))
        for code, path, expected in zip(codes, paths, data):
            if code == 0:
                check("source moved", path.exists(), False)
                check("complete winner", dst.read_bytes() == expected, True)
            else:
                check("complete loser", path.read_bytes() == expected, True)
    finally:
        os.close(write_fd)
        os.close(read_fd)
        for child in children:
            if child.poll() is None:
                child.kill()
            child.wait(timeout=5)
            child.stdout.close()


def main(seeds):
    if sys.platform != "linux" or os.uname().machine != "x86_64":
        print("task_files: skipped, needs Linux x86-64")
        return 0
    source = str(ROOT / "tests" / "files" / "probe.kn")
    with tempfile.TemporaryDirectory() as tmp:
        probe = os.path.join(tmp, "probe")
        r = build(source, probe, "--io", "--files")
        if r.returncode != 0:
            print(r.stdout, r.stderr)
            return 1
        fixed_cases(probe)
        for seed in range(seeds):
            rng = random.Random(seed)
            compare(probe, f"seed {seed}", stepper(rng), rng.choice([5, 20, 60]))
            if len(failures) > 10:
                break
        optimized = os.path.join(tmp, "optimized")
        build(source, optimized, "--io", "--files", "--opt").check_returncode()
        fixed_cases(optimized)
        policy_cases(source, tmp)
        example_cases(tmp)
        manual_case(tmp)
        file_marks(tmp)
        publication_cases(tmp)
    for f in failures:
        print("FAIL", f)
    arch = "aarch64" if TARGET else "x86_64"
    print(f"task_files {arch}: {len(failures)} failures")
    return 1 if failures else 0


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("seeds", type=int, nargs="?", default=300)
    parser.add_argument("--arm", action="store_true")
    options = parser.parse_args()
    if options.arm:
        KERN = ROOT / "kern-cross"
        TARGET = ["--target", "aarch64"]
        RUNNER = ["qemu-aarch64-static"]
    sys.exit(main(options.seeds))
