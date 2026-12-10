#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/time.h> 
#include <string.h>



#define N   19 //Número de hilos
#define It 1e9 //Número de iteraciones totales



// incluir la opción de compilación: -lpthread. -lm


/* 
Resumen de observaciones ( basada en las medicines realizadas en dos ordenadores diferentes):


APARTADO (h) - Comportamiento al usar más hilos que núcleos

Al aumentar el numero de hilos desde pocos hasta el numero máximo de hilos lógicos que se pueden gestionar en paralelo( pasando por el numero de nucleos físicos),
se observa una disminución significativa del tiempo de ejecución.

Al superar el numero de hilos logicos se observa un ligero empeoramiento temporal

Con más hilos aún el tiempo se estabiliza sin mejorar ni empeorar significativamente.


Conclusiones:
El rendimiento óptimo se obtiene usando un número de hilos cercano al de hilos lógicos de la CPU.

Superar ligeramente ese número puede causar un empeoramiento temporal, pero al aumentar más hilos, el tiempo se estabiliza.

Crear muchos hilos por encima de los hilos lógicos no aporta mejoras significativas, aunque tampoco penaliza demasiado, 
salvo en casos extremos de sobrecarga.

Aportación profesor: Lo normal es mejoria hasta el numero de nucleos virtuales, luego empeora un poco, luego mejora respecto al
al tiempo con todos los nucleos virtuales pero muy poco, luego empeora con muchos hilos (en mi ordenador a partir de 400)

//////////////////////////////////////////////////////////////////////////////
Ejemplo concreto

Cores físicos 6
Hilos lógicos 12

Tiempo hilos[3 hilos]: 4.512742
Tiempo secuencial: 11.951249
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 7.438507

Tiempo hilos[6 hilos]: 2.479607
Tiempo secuencial: 11.968732
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 9.489125

iempo hilos[12 hilos]: 2.073722
Tiempo secuencial: 12.022712
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 9.948990

Tiempo hilos[20 hilos]: 2.155149
Tiempo secuencial: 12.027125
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 9.871976

Tiempo hilos[80 hilos]: 2.083987
Tiempo secuencial: 12.127276
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 10.043289

Tiempo hilos[90 hilos]: 2.082052
Tiempo secuencial: 12.144747
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 10.062695

Tiempo hilos[100 hilos]: 2.081887
Tiempo secuencial: 12.054757
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 9.972870

Tiempo hilos[200 hilos]: 2.082557
Tiempo secuencial: 12.118453
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 10.035896

Tiempo hilos[400 hilos]: 2.083264
Tiempo secuencial: 12.053541
Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): 9.970277

////////////////////////////////////////////////////////////////////////////////////////




*/


typedef struct{
    int arg; //Identificador del hilo
    double *sumatorio; //Puntero al sumatorio parcial del hilo
}argumento;

//Comprobación correcta del numero de iteraciones
/*
void *cambio(void *arg){
    argumento *datos = (argumento *)arg;
    int j = datos->arg;
    int fin;
    for(int i=j*(It/N)+1;i<(It/N)*(j+1)+1;i++){
        *datos->sumatorio+=1;
    }
    //printf("final: %d\n",j);
    if(((int)It)%N!=0 && j==0){
        for(int i=(It/N)*N+1;i<=It;i++){
            *datos->sumatorio+=1;
        }
    }
    pthread_exit(NULL);
    
    
}
*/



void *cambio(void *arg){

    // Casteo del argumento a su tipo real
    argumento *datos = (argumento *)arg;
    int j = datos->arg;

    double s=0; //Sumatorio parcial del hilo




    //Realización de cálculos
    // Bucle que calcula la suma parcial para el bloque asignado.
    for(int i=j*(It/N)+1;i<(It/N)*(j+1)+1;i++){
        s+=1/pow(i,2);
    }

    //El hilo 1 se lleva el resto de las iteraciones si It no es múltiplo de N
    // Se asegura de que el hilo 1 (j == 0) asuma el resto de las iteraciones
    if(((int)It)%N!=0 && j==0){
        for(int i=(It/N)*N+1;i<=(long long)It;i++){
            s+=1/pow(i,2);
        }
    }

      // Guardamos el resultado parcial en la variable compartida para este hilo.
    // Como cada hilo tiene su propia posición en sumatorio[], no hay carrera.
    *datos->sumatorio=s;
    pthread_exit(NULL);
    
    
}

int main(int argc, char **argv){
//Array de hilos
pthread_t hilo[N];
//Array para almacenar los sumatorios parciales de cada hilo
double sumatorio[N];

argumento argumentos[N]; //Array de estructuras argumento
double suma=0; //Suma total de los sumatorios parciales

struct timeval start,end;
double overheat;
    //calculo overheat
    gettimeofday(&start,NULL);
    gettimeofday(&end,NULL);
    overheat=(end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec)/1000000.0;


//Inicialización de estructura
for (int i = 0; i < N; i++) {
    sumatorio[i]=0;
    argumentos[i].arg = i;
    argumentos[i].sumatorio = &sumatorio[i];
}

//Creación de hilos
gettimeofday(&start,NULL);
for(int i=0;i<N;i++){
    pthread_create(&hilo[i], NULL, cambio, &argumentos[i]);
}

//main espera a que terminen los hilos
for (int i = 0; i < N; i++) {
    pthread_join(hilo[i], NULL);
}


//Cálculo de la suma de los hilos
for(int i=0;i<N;i++){
    suma+=sumatorio[i];
}
gettimeofday(&end,NULL);
//Fin medición de hilos
double tiempo_hilos=((end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec)/1000000.0)-overheat;


double suma_main=0;
//Calculo secuencial
gettimeofday(&start,NULL);
for(int i=1;i<It;i++){
    suma_main+=1/pow(i,2);
}
gettimeofday(&end,NULL);
double tiempo_sec=((end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec)/1000000.0)-overheat;




printf("suma hilos: %lf\n",suma);
printf("Suma secuencial: %lf\n",suma_main);
printf("Diferencia hilos-secuencial: %lf\n",fabs(suma_main-suma));
printf("Diferencia secuencial-exacto: %lf\n",fabs(suma_main-((M_PI)*(M_PI))/6.0));
printf("Diferencia hilos-exacto: %lf\n",fabs(suma-((M_PI)*(M_PI))/6.0));
printf("Tiempo hilos[%d hilos]: %lf\n",(int)N,tiempo_hilos);
printf("Tiempo secuencial: %lf\n",tiempo_sec);
printf("Diferencia temporal secuancial-hilos (+ si los hilos tardan menos): %lf\n",tiempo_sec-tiempo_hilos);
exit(0);

}
