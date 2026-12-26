#!/usr/bin/env python3
"""Child processes, readiness, clocks and getenv in tasks.

Builds examples/spawn.kn and tests/proc/probe.kn with ./kern and runs them
against local fixtures in a temporary directory. Pass --arm for Linux AArch64 under QEMU.
"""
import os
import pty
import select
import termios
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KERN = ROOT / "kern"
TARGET = []
RUNNER = []
failures = []


def check(name, actual, expected):
    if actual != expected:
        failures.append(f"{name}: expected {expected!r}, got {actual!r}")


def build(source, out, *flags):
    return subprocess.run([KERN, "--json", "build", source, *flags, *TARGET, "-o", out],
                          capture_output=True, text=True, timeout=60)


def spec(*argv, env=None, cwd=None):
    fields = [a.encode() if isinstance(a, str) else a for a in argv]
    data = b"".join(f + b"\0" for f in fields)
    if env is not None or cwd is not None:
        data += b"\0" + b"".join(e.encode() + b"\0" for e in (env or []))
    if cwd is not None:
        data += b"\0" + cwd.encode() + b"\0"
    return data


def run(runner, data, mode=0, limit=5000, env=None):
    started = time.monotonic()
    r = subprocess.run([*RUNNER, runner, str(mode), str(limit)], input=data,
                       capture_output=True, timeout=30, env=env)
    return r.stdout, r.stderr, r.returncode, time.monotonic() - started


def sh(script, **kw):
    return spec("/bin/sh", "-c", script, **kw)


def runner_cases(runner, tmp):
    out, err, code, _ = run(runner, sh("echo out; echo err >&2; exit 7"))
    check("streams", (out, err, code), (b"out\n", b"err\n7\n", 0))
    out, err, code, _ = run(runner, sh("kill -TERM $$"))
    check("signal status", err, b"271\n")
    out, err, code, _ = run(runner, sh("exit 127"))
    check("real exit 127", (out, err, code), (b"", b"127\n", 0))
    out, err, code, _ = run(runner, spec("/nonexistent/program"))
    check("missing program", (err, code), (b"spawn failed\n2\n", 1))
    out, err, code, _ = run(runner, spec("sh", "-c", "echo found"))
    check("path search", (out, err), (b"found\n", b"0\n"))
    out, err, code, _ = run(runner, spec("sh", "-c", "echo x", env=["PATH=/nonexistent"]))
    check("child path", err, b"spawn failed\n2\n")
    out, err, code, _ = run(runner, spec("sh", env=["PATH=/bin", "PATH"]), mode=64)
    check("deleted path", (err, code), (b"spawn failed\n2\n", 1))
    local = tmp / "local-command"
    local.write_text("#!/bin/sh\nprintf local\n")
    local.chmod(0o700)
    out, err, code, _ = run(runner, spec(local.name, env=["PATH=/absent::/bin"], cwd=str(tmp)))
    check("empty path component", (out, err), (b"local", b"0\n"))
    plain = tmp / "plain"
    plain.write_text("#!/bin/sh\necho no\n")
    plain.chmod(0o644)
    out, err, code, _ = run(runner, spec(str(plain)))
    check("not executable", err, b"spawn failed\n13\n")
    out, err, code, _ = run(runner, spec("plain", env=[f"PATH=/nonexistent:{tmp}"]))
    check("searched not executable", err, b"spawn failed\n13\n")
    script = 'printf "%s|%s|%s" "$PROBE_A" "${PROBE_B-unset}" "$PROBE_C"'
    env = dict(os.environ, PROBE_B="inherited", PROBE_C="kept")
    out, err, code, _ = run(runner, sh(script, env=["PROBE_A=1", "PROBE_B", "PROBE_A=2"]), env=env)
    check("environment edits", out, b"2|unset|kept")
    out, err, code, _ = run(runner, spec("/usr/bin/env", env=["ONLY=1"]), mode=64, env=env)
    check("clear environment", out, b"ONLY=1\n")
    edits = ["A=first", "AB=second", "A", "C=3", "A=last=value", "C", "D="]
    out, err, code, _ = run(runner, spec("/usr/bin/env", env=edits), mode=64)
    check("exact keys and final order", (out, err), (b"AB=second\nA=last=value\nD=\n", b"0\n"))
    out, err, code, _ = run(runner, spec("/bin/pwd", cwd=str(tmp)))
    check("working directory", out, (str(tmp) + "\n").encode())
    out, err, code, _ = run(runner, spec("/bin/pwd", cwd=str(tmp / "absent")))
    check("missing directory", err, b"spawn failed\n2\n")
    out, err, code, _ = run(runner, sh("echo a; echo b >&2"), mode=3 << 4)
    check("join stderr", (sorted(out.split()), err), ([b"a", b"b"], b"0\n"))
    out, err, code, _ = run(runner, sh("echo a; echo b >&2"), mode=(1 << 2) | (1 << 4))
    check("null outputs", (out, err), (b"", b"0\n"))
    out, err, code, _ = run(runner, sh("cat; echo done"), mode=1)
    check("null input", out, b"done\n")
    out, err, code, _ = run(runner, sh("grep -E '^Sig(Ign|Blk)' /proc/self/status"))
    lines = dict(line.split(b":\t") for line in out.splitlines())
    check("default sigpipe", int(lines.get(b"SigIgn", b"0"), 16) & (1 << 12), 0)
    check("empty mask", int(lines.get(b"SigBlk", b"1"), 16), 0)
    out, err, code, _ = run(runner, spec("/bin/ls", "/proc/self/fd"))
    check("closed descriptors", sorted(out.split()), [b"0", b"1", b"2", b"3"])
    marker = tmp / "late"
    late = f"(sleep 0.6; touch {marker}) & sleep 5; echo never"
    out, err, code, took = run(runner, sh(late), mode=128, limit=200)
    time.sleep(0.8)
    check("group timeout", (out, err, marker.exists()), (b"", b"timeout\n265\n", False))
    check("prompt timeout", took < 2, True)
    out, err, code, took = run(runner, sh(f"(sleep 0.6; touch {marker}) & sleep 5"), limit=200)
    check("child timeout", err, b"timeout\n265\n")
    big = "head -c 300000 /dev/zero; head -c 200000 /dev/zero >&2"
    out, err, code, _ = run(runner, sh(big))
    check("large streams", (len(out), len(err)), (300000, 200002))
    for name, data in [
        ("empty spec", b""), ("one byte", b"\0"), ("unterminated", b"/bin/true"),
        ("empty program", b"\0x\0"), ("four groups", b"a\0\0b\0\0c\0\0d\0"),
        ("two directories", b"a\0\0\0/\0/\0"), ("bad edit", b"a\0\0=x\0"),
    ]:
        out, err, code, _ = run(runner, data)
        check(name, err, b"spawn failed\n22\n")
    out, err, code, _ = run(runner, sh("true"), mode=3)
    check("bad stdin kind", err, b"spawn failed\n22\n")


def write_cases(tmp):
    source = tmp / "write.kn"
    target = tmp / "write"
    program = """task {
      buf data[8];
      proc main() {
        let n = put(data, 0, "abc");
        try write(1, data, 0, n) else { return errno(); }
        return 0;
      }
    }"""
    source.write_text(program)
    for flags in ([], ["--opt"]):
        r = build(source, target, "--io", *flags)
        if r.returncode:
            sys.exit(r.stderr)
        got = subprocess.run([*RUNNER, target], capture_output=True, timeout=5)
        check("successful write", (got.stdout, got.stderr, got.returncode), (b"abc", b"", 0))
        reader, writer = os.pipe()
        os.close(reader)
        with os.fdopen(writer, "wb") as pipe:
            got = subprocess.run([*RUNNER, target], stdout=pipe, stderr=subprocess.PIPE, timeout=5)
        check("broken pipe", (got.stderr, got.returncode), (b"", 32))
    source.write_text(program.replace("try write", "try let size = write"))
    r = build(source, target, "--io")
    check("write has no binding", '"code":"E78"' in r.stderr, True)


def policy_cases(tmp):
    source = ROOT / "examples" / "spawn.kn"
    r = build(source, tmp / "a", "--io")
    check("needs spawn", '"code":"E09"' in r.stderr, True)
    r = build(source, tmp / "b", "--io", "--spawn", "--spawn")
    check("repeated spawn", r.returncode != 0, True)
    r = build(source, tmp / "c", "--spawn")
    check("needs io", r.returncode != 0, True)
    unused = tmp / "unused.kn"
    unused.write_text("task { proc main() { return 0; } }\n")
    r = build(unused, tmp / "d", "--io", "--spawn")
    check("unused spawn", '"code":"E09"' in r.stderr, True)
    quiet = tmp / "quiet.kn"
    quiet.write_text("task { proc main() { try let t = monotonic() else { return 1; }"
                     " if t > 0 { return 0; } return 2; } }\n")
    r = build(quiet, tmp / "e", "--io")
    check("clock without spawn", r.returncode, 0)
    check("clock runs", subprocess.run([*RUNNER, tmp / "e"]).returncode, 0)
    bare = tmp / "bare.kn"
    bare.write_text("task { words ids[4]; proc main() { return reap(1, 1); } }\n")
    r = build(bare, tmp / "f", "--io", "--spawn")
    check("try only", r.returncode != 0, True)


def clock_cases(tmp, flags):
    source, binary = tmp / "clock.kn", tmp / "clock"
    source.write_text("task { proc main() { try let stamp = unixseconds() else { return 1; }"
                      " number(1,stamp); return 0; } }\n")
    check("wall clock needs io", build(source, binary, *flags).returncode != 0, True)
    result = build(source, binary, "--io", *flags)
    if result.returncode:
        sys.exit(result.stderr)
    before = time.time_ns() // 10**9
    stamp = subprocess.check_output([*RUNNER, binary], timeout=5)
    after = time.time_ns() // 10**9
    check("Unix seconds", before <= int(stamp) <= after, True)
    for expr in ("return unixseconds();", "try unixseconds() else { return 1; } return 0;",
                 "try let t = unixseconds(1) else { return 1; } return t;"):
        source.write_text("task { proc main() { " + expr + " } }\n")
        check(expr, build(source, binary, "--io", *flags).returncode != 0, True)


def terminal_cases(tmp, flags):
    source, binary = tmp / "tty.kn", tmp / "tty"
    source.write_text("""task {
      proc size(fd) {
        try let n=ttysize(fd) else { return 0-errno(); }
        return n;
      }
      proc main() {
        number(1,size(0)); byte(1,32);
        number(1,size(4294967296)); byte(1,32);
        number(1,size(0-1)); return 0;
      }
    }""")
    result = build(source, binary, "--io", *flags)
    if result.returncode:
        sys.exit(result.stderr)
    command = [*RUNNER, binary]
    check("pipe", subprocess.check_output(command, input=b"", timeout=5), b"-25 -22 -22")
    master, slave = pty.openpty()
    try:
        mode = termios.tcgetattr(slave)
        for rows, columns in ((0, 0), (24, 80), (65535, 65535), (3, 512)):
            termios.tcsetwinsize(slave, (rows, columns))
            got = subprocess.check_output(command, stdin=slave, timeout=5)
            check("tty size", got, f"{columns*65536+rows} -22 -22".encode())
        check("terminal modes", termios.tcgetattr(slave), mode)
    finally:
        os.close(slave)
        os.close(master)


def descriptor_policy(tmp, flags):
    source, binary = tmp / "bad.kn", tmp / "bad"
    for expr in ("return ttysize(0);", "try ttysize(0) else { return 1; } return 0;",
                 "try let t=cloexec(0) else { return 1; } return t;",
                 "try cloexec() else { return 1; } return 0;"):
        source.write_text("task { proc main() { " + expr + " } }\n")
        check(expr, build(source, binary, "--io", *flags).returncode != 0, True)
    source.write_text("""task {
      proc main() {
        try cloexec(4294967296) else { return errno(); }
        return 0;
      }
    }""")
    check("cloexec needs io", build(source, binary, *flags).returncode != 0, True)
    result = build(source, binary, "--io", *flags)
    if result.returncode:
        sys.exit(result.stderr)
    check("no descriptor truncation", subprocess.run([*RUNNER, binary], timeout=5).returncode, 22)


def descriptor_cases(tmp, flags):
    source, binary = tmp / "descriptor.kn", tmp / "descriptor"
    source.write_text("""task {
      buf spec[1024];
      words ids[4];
      proc main() {
        let n=read(0,spec,0,1024);
        try let fd=parse64(spec,0,n) else { return 1; }
        try cloexec(fd) else { return 2; }
        try let size=ttysize(fd) else { return 3; }
        if size!=80*65536+24 { return 4; }
        let end=arg(1,spec);
        spec[end]=0;
        let next=put(spec,end+1,"-c");
        spec[next]=0;
        let stop=put(spec,next+1,"test ! -e /proc/self/fd/");
        let last=putnum(spec,stop,fd);
        spec[last]=0;
        try let pid=spawn(spec,last+1,21,ids) else { return 5; }
        try let status=reap(pid,1) else { return 6; }
        return status;
      }
    }""")
    result = build(source, binary, "--io", "--spawn", *flags)
    if result.returncode:
        sys.exit(result.stderr)
    master, slave = pty.openpty()
    try:
        termios.tcsetwinsize(slave, (24, 80))
        result = subprocess.run([*RUNNER, binary, "/bin/sh"], pass_fds=(slave,),
                                input=str(slave).encode(), timeout=5)
        check("descriptor stays local", result.returncode, 0)
    finally:
        os.close(slave)
        os.close(master)


def supervisor_cases(tmp, flags):
    source, binary = tmp / "supervisor.kn", tmp / "supervisor"
    source.write_text("""task {
      buf state[36];
      buf small[35];
      buf event[128];
      words fds[1];
      proc short_get() {
        try ttyget(small) else { return errno(); }
        return 0;
      }
      proc short_set() {
        try ttyset(small) else { return errno(); }
        return 0;
      }
      proc main() {
        if short_get()!=22 || short_set()!=22 { return 1; }
        try ttyget(state) else { return errno(); }
        try ttyset(state) else { return 2; }
        try let copy=passfd(0) else { return 3; }
        if copy<3 { return 4; }
        try let size=ttysize(copy) else { return 5; }
        if size!=80*65536+24 { return 6; }
        close(copy);
        try let fd=ttywatch() else { return 7; }
        fds[0]=fd;
        byte(1,83);
        try let ready=waitfds(fds,1,0,3000) else { return 8; }
        if ready!=1 { return 9; }
        let n=read(fd,event,0,len(event));
        if n!=128 { return 10; }
        return 128+event[0];
      }
    }""")
    denied = build(source, binary, "--io", *flags)
    check("terminal authority", '"code":"E09"' in denied.stderr, True)
    result = build(source, binary, "--io", "--spawn", *flags)
    if result.returncode:
        sys.exit(result.stderr)
    command = [*RUNNER, binary]
    check("reject pipe", subprocess.run(command, input=b"", capture_output=True, timeout=5).returncode, 25)
    master, slave = pty.openpty()
    second, other = pty.openpty()
    try:
        termios.tcsetwinsize(slave, (24, 80))
        original = termios.tcgetattr(slave)
        mismatch = subprocess.run(command, stdin=slave, stdout=other, timeout=5)
        check("different terminals", mismatch.returncode, 25)
        with subprocess.Popen(command, stdin=slave, stdout=slave, start_new_session=True) as child:
            if not select.select([master], [], [], 5)[0] or os.read(master, 1) != b"S":
                child.kill()
                sys.exit("no terminal ready signal")
            child.terminate()
            check("signalfd", child.wait(timeout=5), 143)
        check("roundtrip", termios.tcgetattr(slave), original)
    finally:
        for fd in (master, slave, second, other):
            os.close(fd)


def process_cases(tmp, flags):
    supervisor_cases(tmp, flags)
    descriptor_policy(tmp, flags)
    descriptor_cases(tmp, flags)
    terminal_cases(tmp, flags)
    clock_cases(tmp, flags)
    runner = tmp / "spawn"
    r = build(ROOT / "examples" / "spawn.kn", runner, "--io", "--spawn", *flags)
    if r.returncode:
        sys.exit(f"build failed: {r.stderr}")
    probe = tmp / "probe"
    r = build(ROOT / "tests" / "proc" / "probe.kn", probe, "--io", "--spawn", *flags)
    if r.returncode:
        sys.exit(f"build failed: {r.stderr}")
    env = dict(os.environ, PROBE_VALUE="abc", PROBE_LONG="123456789")
    env.pop("PROBE_MISSING", None)
    got = subprocess.run([*RUNNER, probe], capture_output=True, env=env, timeout=30)
    expected = ("abc 3|-7|-2|-22|-22|-22|-22|-22|-22|-22|1|-11|0|0|-10|"
                "-22|-22|-22|-22|-22|-22|-22|-22|0|-9|-9|1|1|"
                "4611686018427387904|-22|-22|-22|-22|")
    check("probe", got.stdout.decode().replace("\n", "|"), expected)
    runner_cases(runner, tmp)


def main():
    for flags in ([], ["--opt"]):
        with tempfile.TemporaryDirectory() as name:
            process_cases(Path(name), flags)
    with tempfile.TemporaryDirectory() as name:
        write_cases(Path(name))
        policy_cases(Path(name))
    for line in failures:
        print(line)
    if failures:
        sys.exit(1)
    print("aarch64" if TARGET else "x86_64", "process operations passed")


if __name__ == "__main__":
    if sys.argv[1:] == ["--arm"]:
        KERN = ROOT / "kern-cross"
        TARGET = ["--target", "aarch64"]
        RUNNER = ["qemu-aarch64-static"]
    elif sys.argv[1:]:
        sys.exit("usage: task_proc.py [--arm]")
    main()
