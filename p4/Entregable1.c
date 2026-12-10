#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/time.h> 
#include <string.h>
#define N 6 //Número de hilos
#define Modificar 3 //Cada cuantos iteraciones ceden los generosos


// incluir la opción de compilación: -lpthread, -lm

// Cuando un hilo llama a sched_yield(), renuncia voluntariamente al 
// resto del tiempo de CPU que le quedaba en su turno actual.
// Así se comportan como "hilos generosos" frente a los "competitivos".


// Estructura empleada para pasar parámetros a los hilos (pthread_create
// solo admite una función con un argumento tipo void*)
typedef struct{
    int arg; //Identificador del hilo
    double tiempo;  //tiempo de ejecución del hilo
    double proporcion; //Aproximacion de pi obtenida por el hilo
}argumento;




//Función que ejecutan los hilos
void *cambio(void *arg){
    struct timeval start,end;


    // Cálculo del overhead (tiempo que tarda en ejecutarse gettimeofday)
    struct timeval start_over, end_over;
    double overheat;
    gettimeofday(&start_over, NULL);
    gettimeofday(&end_over, NULL);
    overheat = (end_over.tv_sec - start_over.tv_sec) + (end_over.tv_usec - start_over.tv_usec) / 1000000.0;

    
    // Casteo del argumento a su tipo real
    argumento *datos = (argumento *)arg;
    int j = datos->arg;

    int contador=0;
    int utiles=0;

    //Inicio medición
    gettimeofday(&start,NULL);

    //Calculo de pi mediante Montecarlo

    //Generación de 1e9 puntos aleatorios y cálculo de la proporción de puntos dentro del círculo
    for(int i=0; i<1e9;i++){
    double x = drand48();
    double y = drand48();
    //printf("x: %lf, y: %lf\n",x,y);
    contador++;

        // Comprobación si el punto está dentro del círculo
        if((x*x+y*y)<=1.0){
            utiles++;
        }

         // Los hilos "generosos" (pares) ceden la CPU cada cierto número de iteraciones
         // Los hilos "competitivos" (impares) no ceden la CPU
        if(j%2==0 && i%Modificar==0){
            sched_yield();
        }
    }
    gettimeofday(&end,NULL);
    //Fin medición tiempo

    //Cálculo del tiempo total segundos
    double tiempo=(end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec)/1000000.0 - overheat;

    //Calculo de la proporcion pi= 4*(puntos_dentro_circulo/total_puntos)
    double proporcion=((double)utiles)/((double)contador)*4;

    //Almacenamiento de resultados en la estructura
    datos->proporcion=proporcion;
    datos->tiempo=tiempo;

    pthread_exit(NULL);
    
    
}

int main(int argc, char **argv){

//Declaración variables
pthread_t hilo[N];
argumento argumentos[N];


//Creación de hilos
for (int i = 0; i < N; i++) {
    argumentos[i].arg = i;
    pthread_create(&hilo[i], NULL, cambio, &argumentos[i]);
}

// esperar a que todos los hilos terminen
for (int i = 0; i < N; i++) {
    pthread_join(hilo[i], NULL);
}
    
    // Ordenar de menor a mayor por tiempo (burbuja)
    for (int i=0; i<N-1; i++) {
        for (int j =0; j <N-i-1; j++) {
            if (argumentos[j].tiempo > argumentos[j+1].tiempo) {
                argumento temp = argumentos[j];
                argumentos[j] = argumentos[j+1];
                argumentos[j+1] = temp;
            }
        }
    }

    // Imprimir resultados ordenados
    printf("Resultados ordenados (menor a mayor tiempo):\n");
    for (int i = 0; i < N; i++) {
        //Diferenciamos entre generosos y competitivos
        if(argumentos[i].arg%2==0){
        printf("Hilo %d (generoso) -> Tiempo: %lf, Proporcion: %lf\n", 
               argumentos[i].arg, argumentos[i].tiempo, argumentos[i].proporcion);
        }else{
        printf("Hilo %d (competetivo) -> Tiempo: %lf, Proporcion: %lf\n", 
            argumentos[i].arg, argumentos[i].tiempo, argumentos[i].proporcion);
        }
    }


exit(EXIT_SUCCESS);

}