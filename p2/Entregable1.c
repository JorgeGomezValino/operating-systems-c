#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>


//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

int i = 1; // Variable global
int *pi=&i; //Puntero a i
void main(void) {
    int j = 10; // Variable local
    int *pj=&j; //Puntero a j
    int *p; //Puntero a p
    p = (int *)malloc(3*sizeof(int)); //Reserva espacio para 3 enteros
    p[0]=100;
    p[1]=101;
    p[2]=102;
    FILE *fp;
    fp=fopen("datos.txt","r+");
    pid_t rc = fork(); // Crea un nuevo proceso
    if (rc < 0) {
        printf("Problema con el fork\n");
        exit(1);
    }
    sleep(1); // Pausa para mejorar la visualizacion de la salida por pantalla

    printf("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- Antes de modificar -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\n");
    sleep(1); // Pausa para mejorar la visualizacion de la salida por pantalla
    if(rc==0){
        printf("Hijo: Valor variable goblal i: %d\n",i);
        printf("Hijo: Direccion variable goblal i: %p\n",pi);
        printf("Hijo: Valor variable local j: %d\n",j);
        printf("Hijo: Direccion variable local j: %p\n",pj);
        printf("Hijo: Valor primer elemento variable dinamica : %d\n",p[0]);
        printf("Hijo: Direccion variable dinamica: %p\n",p);
    }else{
        printf("Padre: Valor variable goblal i: %d\n",i);
        printf("Padre: Direccion variable goblal i: %p\n",pi);
        printf("Padre: Valor variable local j: %d\n",j);
        printf("Padre: Direccion variable local j: %p\n",pj);
        printf("Padre: Valor primer elemento variable dinamica : %d\n",p[0]);
        printf("Padre: Direccion variable dinamica: %p\n",p);
    }
    sleep(1);
    printf("\n");
    printf("\n");
    printf("Seccion de caracteristicas de los procesos");
    sleep(1);
    if (rc == 0) {
        // Proceso hijo
        printf("Hola, soy el hijo (PID: %d)\n", getpid());//ID del hijo
        printf("Mi padre es (PPID: %d)\n", getppid());//Id del padre del proceso, en este caso el hijo
        printf("ID del usuario real (soy hijo): %d\n", getuid());//id del usuario del proceso
        printf("ID efectivo del usuario (soy hijo): %d\n", geteuid());//id del usuario efectivo del proceso
        printf("ID del grupo real (soy hijo): %d\n", getgid());//id del grupo de usuario al que pertenece el usuario del proceso
        printf("PATH del hijo: %s\n", getenv("PATH"));//PATH de los procesos
        j=3;
        i=7537;
        p[0]=3;
        p[1]=3;
        p[2]=3;
    } else {
        // Proceso padre
        printf("Hola, soy el padre (PID: %d)\n", getpid()); //ID del padre
        printf("El abuelo es (PPID: %d)\n", getppid()); // ID del padre del proceso, en este caso, el padre
        printf("ID del usuario real(soy padre): %d\n", getuid());  //id del usuario del proceso
        printf("ID efectivo del usuario(soy padre): %d\n", geteuid()); //id del usuario efectivo del proceso
        printf("ID del grupo real(soy padre): %d\n", getgid()); //id del grupo de usuario al que pertenece el usuario del proceso
        printf("PATH del padre: %s\n", getenv("PATH")); //PATH de los procesos
    }
    sleep(1); // Pausa
    printf("\n");
    printf("\n");
    printf("Seccion de variable post-mosdificacion\n");
    sleep(1); // Pausa

    if(rc==0){
        printf("Hijo: Valor variable goblal i: %d\n",i);
        printf("Hijo: Direccion variable goblal i: %p\n",pi);
        printf("Hijo: Valor variable local j: %d\n",j);
        printf("Hijo: Direccion variable local j: %p\n",pj);
        printf("Hijo: Valor primer elemento variable dinamica : %d\n",p[0]);
        printf("Hijo: Direccion variable dinamica: %p\n",p);
    }else{
        printf("Padre: Valor variable goblal i: %d\n",i);
        printf("Padre: Direccion variable goblal i: %p\n",pi);
        printf("Padre: Valor variable local j: %d\n",j);
        printf("Padre: Direccion variable local j: %p\n",pj);
        printf("Padre: Valor primer elemento variable dinamica : %d\n",p[0]);
        printf("Padre: Direccion variable dinamica: %p\n",p);
    }
    free(p);
    printf("Introduce un numero(rapido por favor): \n");
    scanf(" %d",&j);
    if(rc==0){
        printf("Hijo: Variable j: %d\n",j);
        fprintf(fp,"hola soy el hijo");
    }else{
        printf("Padre: Variable j: %d\n",j);
    }
    sleep(8);
    if(rc==0){
         fprintf(fp,"hola soy el hijo\n");
    }else{
         fprintf(fp,"hola soy el padre\n");
    }

    fclose(fp);
    exit(0);
}
