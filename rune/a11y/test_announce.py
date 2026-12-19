"""Live message order, bounded lanes, late events, and repeat markers."""
from pathlib import Path
from struct import iter_unpack, pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from rune.harness import ROOT, TARGETS


def builds():
    storage = (HERE/'announcement_storage.kn').read_text()
    harness = (HERE/'announce_test.kn').read_text()
    assert storage in harness
    for arch, runner in TARGETS:
        with TemporaryDirectory() as work:
            exe = Path(work)/'trace'
            run([ROOT/'kern-cross', 'build', HERE/'announce_test.kn', '--include',
                 HERE.parents[1], '--io', '--opt', '--target', arch, '-o', exe],
                check=True, timeout=30)
            yield arch, [*runner, exe]


def check(command):
    events = bytearray()
    def step(op, value=0, kind=0, active=1, now=1):
        events.extend(pack('<5I', op, value, kind, active, now))
    def say(value, priority=1):
        step(1, value, priority)
    def drain(cursor, size):
        for n in range(size+1):
            step(5, cursor+n)
    say(1)
    say(2, 2)
    say(3)
    say(4, 2)
    say(0, 2)
    say(5, 0)
    drain(0, 4)
    say(6, 2)
    for i in range(12):
        say(10+i)
    drain(4, 9)
    step(0)
    for i in range(9):
        say(31+i)
    say(40, 2)
    drain(0, 9)
    step(0)
    say(41, 2)
    step(2)
    say(42)
    say(41, 2)
    step(0)
    say(43, 2)
    say(44, 2)
    step(2)
    say(45)
    for _ in range(3):
        step(4)
        step(2)
    step(0)
    say(46)
    say(47)
    step(3)
    step(1, 48, 1, 0, 100)
    step(2, now=1599)
    step(4, now=1600)
    step(6, 2**32-1, now=1601)
    step(1, 49, 2, now=1602)
    rows=list(iter_unpack('<6I',check_output(command,input=events,timeout=10)))
    assert len(rows)*20 == len(events)
    drained=[r[5] for r,e in zip(rows,iter_unpack('<5I', events)) if e[0]==5]
    assert rows[5][:3]==(2,2,1)
    assert drained[:5]==[2,4,1,3,0]
    assert drained[5:15]==[6,*range(14,22),0]
    assert drained[15:]==[40,*range(32,40),0]
    assert rows[-24][:4]==(41,2,1,0), rows[-24]
    assert rows[-21][:4]==(41,2,2,1), rows[-21]
    assert rows[-16][0]==43
    assert rows[-15][0]==44 and rows[-15][5]==1
    assert rows[-13][0]==45 and rows[-13][5]==1
    assert rows[-11][5]==0
    assert rows[-4][0]==48 and rows[-4][4]==1
    assert rows[-3][4:]==(0,0)
    assert rows[-1][:4]==(49,2,0,1)
    return len(rows)


if __name__ == '__main__':
    for cpu, command in builds():
        print(cpu, check(command), 'live message transitions passed')
