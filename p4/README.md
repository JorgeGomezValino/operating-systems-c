# P4 — POSIX threads and performance

- `Entregable1.c`: estimates pi using Monte Carlo in six threads and compares threads that voluntarily yield CPU time with threads that do not.
- `Entregable2.c`: parallel versus sequential summation of 1/i² and comparison with pi²/6.

Compile each with `gcc Entregable1.c -o e1 -pthread -lm` or `gcc Entregable2.c -o e2 -pthread -lm`. Original iteration counts are very large. The first uses shared drand48 state; no thread-safety or speedup guarantee is implied.
