# P2 — Process management

- `Entregable1.c`: parent/child memory, process identifiers, environment and inherited file streams after fork.
- `Entregable2.c`: child processes, execl and wait/exit status.
- `Entregable3.c`: distributes the mean of tan(sqrt(i)) across child processes, aggregates partial results from a file and compares with sequential computation and timing.

Compile separately on Linux: `gcc Entregable1.c -o e1`, `gcc Entregable2.c -o e2`, `gcc Entregable3.c -o e3 -lm`. The first requires an existing writable `datos.txt` and interactive input. Example for the third: `./e3 10000 4`. Numerical correctness has not been validated.
