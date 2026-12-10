#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(){
    int status1, status2;
    pid_t h1 = fork();
    if(h1<0){
        printf("Error en el fork\n");
        exit(1);
    }
    if(h1>0){ // Proceso padre. Lo hacemos aquí para que no se cree un proceso nieto
        pid_t h2 = fork();
        if(h2<0){
            printf("Error en el fork\n");
            exit(1);
        }

        if(h2>0){ // Proceso padre
            sleep(10);
            printf("Soy el padre, mi PID es %d y el PID de mi padre es %d\n",getpid(),getppid());
            printf("El padre va a esperar a que mueran sus hijos\n");
            wait(&status1); // Espera a que muera un hijo
            printf("codigo de salida %d: \n",WEXITSTATUS(status1));
            printf("El padre va a morrir\n");
            exit(10);
        } else if(h2 == 0){ // Proceso hijo 2
            printf("Soy el hijo 2, mi PID es %d y el PID de mi padre es %d\n",getpid(),getppid());
            printf("El hijo 2 va a morrir\n");
            exit(34);
        }
    
    } else if(h1 == 0){
        printf("Soy el hijo 1, mi PID es %d y el PID de mi padre es %d\n",getpid(),getppid());
        sleep(10);
        execl("/bin/echo", "echo", "Hola, soy el proceso", NULL);
        sleep(10);
        printf("Comprobacion");//No hara el print porque con execl se marcha a ejecutar otro programa
        
    }
    printf("codigo de salida %d: \n",WEXITSTATUS(status1));
    return 0;
}