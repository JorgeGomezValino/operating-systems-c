#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char **argv) {
    pid_t pid;
    int *p;

    printf("PID del proceso padre: %d\n", getpid());

    pid = fork();
    if (pid < 0) {
        perror("Error en fork");
        exit(1);
    }

    if (pid == 0) { // Proceso hijo
        printf("PID del proceso hijo: %d\n", getpid());
        int hola;
        printf("Introduzca un numero (0-9) para seguir con la ejecucion.\n");
        scanf("%d", &hola);
        // Realiza un malloc
        p = (int*)malloc(sizeof(int));
        if (p == NULL) {
            perror("Error en malloc");
            exit(1);
        }
        printf("Memoria asignada en el proceso hijo: %p\n", (void*)p);

        printf("Introduzca otro numero (0-9) para continuar con execv.\n");
        scanf("%d", &hola);

        // Hago execv con aux4.c
        char *args[] = {"./aux", NULL};
        if (execv(args[0], args) == -1) {
            perror("Error en execv. Debes compilar primero aux4.c y nombrar el ejecutable como 'aux'");
            free(p); // Liberar memoria en caso de error
            exit(1);
        }
    } else { // Proceso padre
        wait(NULL); // Espera a que el proceso hijo termine
        printf("Proceso hijo terminado.\n");
    }

    exit(0);
}