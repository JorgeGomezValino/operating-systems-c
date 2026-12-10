#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <string.h>

int i_glob=1;
float f_glob=2.5;
char str_glob[]="hola";
int array_glob[50];



int main(int argc, char **argv) {
    int i_local=1;
    float f_local=2.5;
    char str_local[]="adios";
    int array_3D[10][10][10];
    printf("Integer global: %d con puntero: %p\n", i_glob, &i_glob);
    printf("Float global: %.2f con puntero: %p\n", f_glob, &f_glob);
    printf("String global: %s con puntero: %p\n", str_glob, str_glob);
    printf("Array global: %p\n", (void*)array_glob);
    printf("Integer local: %d con puntero: %p\n", i_local, &i_local);
    printf("Float local: %.2f con puntero: %p\n", f_local, &f_local);
    printf("String local: %s con puntero: %p\n", str_local, str_local);

    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            for(int k=0;k<10;k++){
                int value = i*100 + j*10 + k;
                array_3D[i][j][k] = value;
            }
        }
    }
    printf("Puntero a matriz 3D: %p\n",&array_3D);
    int n=getpid();
    printf("PID proceso: %d\n",n);
    printf("Puntero a main: %p\n",(void*)&main);
    scanf("%d",&i_local);
    return 0;
}


