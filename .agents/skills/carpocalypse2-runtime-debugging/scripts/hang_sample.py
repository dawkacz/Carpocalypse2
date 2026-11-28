"""Sample where every thread of a running (possibly hung) game is executing.

    python hang_sample.py <pid> --map build32\\carpocalypse2.map [--samples 40]

Suspends each thread briefly, reads EIP, resumes, repeats. Threads sitting in system DLLs
(waits) show as 'outside exe' plus the nearest exe return addresses on their stack.
A main thread that keeps showing the same one or two functions is the spin.
No debugger is attached, so this works on a game the user is running normally.
"""
import argparse
import collections
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from memlib import Map, Process, k32, thread_ids, thread_context, stack_candidates  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pid", type=int)
    ap.add_argument("--map", required=True)
    ap.add_argument("--samples", type=int, default=40)
    ap.add_argument("--interval", type=float, default=0.05)
    a = ap.parse_args()

    m = Map(a.map)
    # the exe shares the map's base name (build32\carpocalypse2.map -> carpocalypse2.exe)
    p = Process(a.pid, os.path.splitext(os.path.basename(a.map))[0].encode() + b".exe")
    sym = lambda live: m.lookup(p.static(live))  # noqa: E731
    counts = collections.defaultdict(collections.Counter)
    callers = {}
    for _ in range(a.samples):
        for tid in thread_ids(a.pid):
            h = k32.OpenThread(0x1FFFFF, False, tid)
            if not h:
                continue
            k32.Wow64SuspendThread(h)
            regs = thread_context(h)
            if regs:
                where = sym(regs["eip"])
                if where is None:
                    where = "outside exe"
                    if tid not in callers:
                        callers[tid] = [s for _, _, s in stack_candidates(p.read, regs["esp"], sym, limit=4, span=0x800)]
                counts[tid][where] += 1
            k32.ResumeThread(h)
            k32.CloseHandle(h)
        time.sleep(a.interval)

    # busiest-in-exe threads first
    def in_exe(tid):
        return sum(n for w, n in counts[tid].items() if w != "outside exe")
    for tid in sorted(counts, key=in_exe, reverse=True):
        print("thread %d" % tid)
        for where, n in counts[tid].most_common(6):
            extra = ""
            if where == "outside exe" and callers.get(tid):
                extra = "  <- " + " <- ".join(callers[tid])
            print("  %3d x %s%s" % (n, where, extra))


if __name__ == "__main__":
    main()
