"""Exercise nonblocking local streams on both Linux task targets."""
import errno
import os
import resource
from pathlib import Path
import socket
import subprocess
import tempfile


def check(root, arm, opt):
    compiler = './metal-cross' if arm else './metal'
    target = ['--target', 'aarch64'] if arm else []
    runner = ['qemu-aarch64-static'] if arm else []
    out = root/'client'
    cmd = [compiler, '--json', 'build', 'tests/proc/local.kn', '--io', *target, *opt, '-o', out]
    denied = subprocess.run(cmd, capture_output=True, timeout=10)
    assert denied.returncode and b'E09' in denied.stderr
    subprocess.run([*cmd[:-2], '--spawn', *cmd[-2:]], check=True, timeout=10)

    def error(code, *args):
        result = subprocess.run([*runner, out, *args], capture_output=True, timeout=4)
        assert (result.returncode, result.stdout, result.stderr) == (code, b'', b''), result

    for name in ('', 'relative', '/'+'x'*107):
        error(errno.EINVAL, name)
    for mode in ('/', '/x', '/xy'):
        error(errno.EINVAL, '/tmp', mode)
    error(errno.ENOENT, root/'missing')
    subprocess.run([*runner, out, root/'missing', 'repeat', '128'], check=True, timeout=4,
                   preexec_fn=lambda: resource.setrlimit(resource.RLIMIT_NOFILE, (32, 32)))
    name = str(root) + '/' + 'x'*(106-len(bytes(root)))
    assert len(name.encode()) == 107
    with socket.socket(socket.AF_UNIX) as listener:
        listener.settimeout(3)
        listener.bind(name)
        listener.listen(0)
        with subprocess.Popen([*runner, out, name]) as child:
            with listener.accept()[0] as peer:
                peer.settimeout(3)
                links = Path('/proc', str(child.pid), 'fd')
                sockets = [f for f in links.iterdir() if str(f.readlink()).startswith('socket:')]
                assert len(sockets) == 1
                info = (links.parent/'fdinfo'/sockets[0].name).read_text()
                flags = int(info.split('flags:')[1].split()[0], 8)
                assert flags & 0x80800 == 0x80800
                peer.sendall(b'a\0b')
                assert peer.recv(3, socket.MSG_WAITALL) == b'a\0b'
                assert peer.recv(1) == b''
                assert child.wait(timeout=4) == 0
        with socket.socket(socket.AF_UNIX) as queued:
            queued.connect(name)
            error(errno.EAGAIN, name)
    error(errno.ECONNREFUSED, name)
    Path(name).unlink()
    cmd[3] = 'tests/proc/share.kn'
    denied = subprocess.run(cmd, capture_output=True, timeout=10)
    assert denied.returncode and b'E09' in denied.stderr
    subprocess.run([*cmd[:-2], '--spawn', *cmd[-2:]], check=True, timeout=10)
    parent, child = socket.socketpair()
    with parent, child:
        subprocess.run([*runner, out], stdin=child, check=True, timeout=4)
        parent.settimeout(2)
        data, fds, flags, addr = socket.recv_fds(parent, 10, 1)
        assert data == b'header' and len(fds) == 1 and not flags
        with os.fdopen(fds[0], 'rb') as shared:
            shared.seek(0)
            assert shared.read() == b'shared bytes'
    cmd[3] = 'tests/proc/receive.kn'
    denied = subprocess.run(cmd, capture_output=True, timeout=10)
    assert denied.returncode and b'E09' in denied.stderr
    subprocess.run([*cmd[:-2], '--spawn', *cmd[-2:]], check=True, timeout=10)
    parent, child = socket.socketpair()
    with parent, child:
        for i in range(32):
            assert socket.send_fds(parent, [b'x'], [0]*9) == 1
        parent.sendall(b'\0')
        for count in (1, 8):
            files = [os.memfd_create('fixture') for _ in range(count)]
            try:
                for i, fd in enumerate(files):
                    os.write(fd, bytes([i+1]))
                    os.lseek(fd, 0, 0)
                assert socket.send_fds(parent, [bytes([count])], files) == 1
            finally:
                for fd in files:
                    os.close(fd)
        parent.shutdown(socket.SHUT_WR)
        subprocess.run([*runner, out], stdin=child, check=True, timeout=5,
                       preexec_fn=lambda: resource.setrlimit(resource.RLIMIT_NOFILE, (32, 32)))
    cmd[3] = "tests/proc/pipe.kn"
    denied = subprocess.run(cmd, capture_output=True, timeout=10)
    assert denied.returncode and b"E09" in denied.stderr
    subprocess.run([*cmd[:-2], "--spawn", *cmd[-2:]], check=True, timeout=10)
    subprocess.run([*runner, out], check=True, timeout=5)
    small = root/"small.kn"
    small.write_text(Path(cmd[3]).read_text().replace("words ends[3]", "words ends[1]"))
    cmd[3] = small
    denied = subprocess.run([*cmd[:-2], "--spawn", *cmd[-2:]], capture_output=True, timeout=10)
    assert denied.returncode and b"E75" in denied.stderr, denied
    print('PASS localconnect, memoryfile, sendfd, recvfds, pipefds', compiler, opt)


if __name__ == '__main__':
    for arch in (False, True):
        for flags in ([], ['--opt']):
            with tempfile.TemporaryDirectory(dir='/tmp') as directory:
                check(Path(directory), arch, flags)
