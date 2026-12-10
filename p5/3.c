#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <string.h>


int main(int argc, char **argv) {
    int *p;
    int hola;
    printf("PID proceso: %d\n",getpid());
    //printf("Puntero a main: %p\n",(void*)&main);
    scanf("%d", &hola);
    p=(int*)malloc(sizeof(int));
    scanf("%d", &hola);
    //printf("Puntero p: %p\n",p);
    //Cuando se ejecuta el free(p), realmente el sistema el operativo no libera los recursos hasta que nota que se necesitan, 
    //Entonces, si hacemos malloc; free; realamente no se liberan recursos, a no ser que se haga otro malloc despues.
    free(p);
    scanf("%d", &hola);
    //int *q;
    //q=(int*)malloc(sizeof(int));
    //printf("Puntero q: %p",q);
    //exit(0);
}

