#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <string.h>

void f1(int enterof1) {
    int a = 1;
    printf("Puntero a f1: %p\n", &f1);
    printf("Puntero a variable local a en f1: %p\n", &a);
    printf("Puntero a parametro enterof1 en f1: %p\n", &enterof1);
    scanf("%d", &a);
}

void f2(int enterof2){
    int j=2;
    printf("Puntero a f2: %p\n", &f2);
    printf("Puntero a variable local a en f2: %p\n", &j);
    printf("Puntero a parametro enterof2 en f2: %p\n",&enterof2);
    scanf("%d",&j);
}

int main(int argc, char **argv) {
    int enterof1=11;
    int enterof2=22;
    printf("Puntero a enterof1 en main: %p\n",&enterof1);
    printf("Puntero a enterof2 en main: %p\n",&enterof2);
    int j;
    scanf("%d",&j);
    int n=getpid();
    printf("PID proceso: %d\n",n);
    printf("Puntero a main: %p\n",(void*)&main);
    f1(enterof1);
    scanf("%d",&enterof1);
    f2(enterof2);
    scanf("%d",&enterof2);
    return 0;
}

