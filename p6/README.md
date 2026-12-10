# P6 — Shared memory and signals

`E1.c` implements cooperative text transformation between a parent and child process. The parent converts letters to uppercase, while the child expands digits into asterisks. They coordinate using SIGUSR1, signal masks and sigsuspend, and exchange data through shared memory. The program uses mmap, mremap, ftruncate and msync to map and resize files and write the result.

Build on Linux (mremap is Linux-specific):

```bash
gcc E1.c -o e1
```

The program takes two distinct existing writable files as arguments. Use disposable copies: the output is resized and overwritten. The supplied text files are original practice artifacts; texto2.txt is a previous output, not a validated expected result for prueba.txt. The code is retained unchanged, including limitations in its buffer sizing, input/output split and signal handling. Runtime correctness has not been verified.
