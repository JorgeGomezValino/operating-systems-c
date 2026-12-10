#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

int global = 42;

void* funcion_hilo(void* arg){
    int copia_local = *(int*)arg;
    
    int producto = global * copia_local;

    void *p = malloc(100);

    printf("Hilo %lu\n", pthread_self());
    printf("Hilo %lu: Valor de la variable local recibida: %d\n", pthread_self(), copia_local);
    printf("Hilo %lu: Nuevo valor de la variable local (global * parametro): %d\n", pthread_self(), producto);

    printf("Hilo %lu: Direccion de la variable global: %p\n", pthread_self(), (void*)&global);
    printf("Hilo %lu: Direccion del parametro 'arg': %p\n", pthread_self(), (void*)&arg);
    printf("Hilo %lu: Direccion de 'copia_local': %p\n", pthread_self(), (void*)&copia_local);
    printf("Hilo %lu: Direccion de 'producto': %p\n", pthread_self(), (void*)&producto);
    printf("Hilo %lu: Direccion de memoria dinamica (malloc): %p\n", pthread_self(), (void*)p);

    free(p);
    return NULL;
}

int main(void) {
    int local = 84; 
    int hola;       

    printf("PID del proceso: %d\n", (int)getpid());
    printf("Valor de la variable global: %d\n", global);
    printf("Valor de la variable local 'local': %d\n", local);

    printf("Hilo principal\n");
    printf("Direccion de la variable global: %p\n", (void*)&global);
    printf("Direccion de la variable local 'local': %p\n", (void*)&local);
    printf("Direccion de la variable local 'hola': %p\n", (void*)&hola);

    pthread_t hilo1, hilo2;
    if (pthread_create(&hilo1, NULL, funcion_hilo, (void*)&local) != 0) {
        perror("Error al crear el hilo 1");
        exit(1);
    }
    if (pthread_create(&hilo2, NULL, funcion_hilo, (void*)&local) != 0) {
        perror("Error al crear el hilo 2");
        exit(1);
    }

    sleep(1); // Esperamos un momento para que los hilos inicien
    printf("\nIntroduzca un numero (0-9) para finalizar la ejecucion:\n");
    scanf("%d", &hola);

    pthread_join(hilo1, NULL);
    pthread_join(hilo2, NULL);

    return 0;
}
