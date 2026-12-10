# P5 — Memory management

| File | Experiment |
| --- | --- |
| 1.c | Addresses of global and local variables, arrays and program code |
| 2.c | Function addresses, parameters and stack frames |
| 3.c | Dynamic allocation and release with malloc/free |
| 4.c, aux4.c | Child process memory allocation followed by execv |
| 5.c | Static versus dynamic linking of the math library |
| 6.c | Shared global memory and separate thread-local stack variables |

Compile each independently with GCC on Linux. For example:

```bash
gcc 1.c -o exercise1
gcc aux4.c -o aux
gcc 4.c -o exercise4
gcc 5.c -o exercise5 -lm
gcc 5.c -o exercise5-static -static -lm
gcc 6.c -o exercise6 -pthread
```

The static build requires the relevant static libraries. Several exercises pause for console input so process memory mappings can be inspected with Linux tools such as pmap or /proc/PID/maps.
