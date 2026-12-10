# Operating Systems — C / POSIX

**Operating Systems I · Computer Engineering · USC**

A collection of practical exercises in C exploring Unix/Linux process management, concurrency, memory management and interprocess communication.

| Practice | Focus | Main concepts |
| --- | --- | --- |
| [P2 — Process management](p2/) | Process creation and parallel numerical computation | fork, wait, waitpid, exec, process IDs, timing |
| [P3 — Process resources](p3/) | Parent/child memory and inherited resources | Address spaces, heap, stack, user IDs, file streams, exit status |
| [P4 — Multithreading](p4/) | Thread scheduling and numerical performance experiments | POSIX threads, sched_yield, Monte Carlo, parallel summation |
| [P5 — Memory management](p5/) | Virtual address space and memory allocation experiments | Stack, heap, static/dynamic linking, fork/exec, thread memory |
| [P6 — Interprocess communication](p6/) | Cooperative text transformation using shared memory and signals | mmap, mremap, msync, SIGUSR1, sigsuspend, file mapping |

## Build environment

Use Linux with GCC and POSIX development libraries. Each C file is a separate exercise; do not link every file in the repository into one executable. See each practice's README for example compilation commands and prerequisites.

## Scope

The original source files are preserved as supplied. P3 contains two exercises also found in P2; the original practice grouping is retained. The descriptions are derived from the source code, not from official assignment statements. These are educational experiments, including demonstrations of process and memory behavior rather than production-ready applications. Compilation and runtime verification are not claimed for this export.

**Technologies:** C · Linux · GCC · POSIX · pthreads · IPC · system calls · concurrent programming
