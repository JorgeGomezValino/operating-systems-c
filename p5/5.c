#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <unistd.h>

// Comprueba lo que ocurre cuando un proceso, con una función matemática como sin, se compila para que enlace la librería matemática de forma estática y cuando lo hace de forma dinámica
int main(void) {
    double resultado;
    int hola;
    printf("PID proceso: %d\n", (int)getpid());
    printf("Introduzca un numero (0-9) para calcular su seno:\n");
    scanf("%d", &hola);
    resultado = sin((double)hola);
    printf("El seno de %d es %f\n", hola, resultado);
    printf("Introduzca otro numero (0-9) para finalizar la ejecucion:\n");
    scanf("%d", &hola);
    exit(0);
}