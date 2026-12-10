#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <signal.h>
#include <ctype.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

///////////////////////////////////////////////////////////////////////////////////


int paso_a_numero(char c){
    if((c>='0')&&(c<='9')){
        return c - '0';
    }
    return -1;
}

static void gestion(int numero_de_senhal) {
    switch (numero_de_senhal) {
        case SIGUSR1:
            printf("\nSeñal recibida, soy el proceso con pid: %d\n", getpid());
            // Solo imprimir, no terminar el proceso
            break;
        default:
            printf("Señal desconocida recibida: %d\n", numero_de_senhal);
    }
}

int main(int argc,char **argv){
    if(argc<3){
        perror("Formato <archivo_entrada.txt> <archivo_salida.txt>\n");
        exit(0);
    }

    //los nombres de los archivos de entrada y salida deben ser distintos
    if(!strcmp(argv[1],argv[2])){
        perror("El archivo de entrada y de salida es el mismo");
        exit(0);
    }
    
    //Abrimos archivo de entrada
    int fd_entrada=open(argv[1],O_RDWR);
    if(fd_entrada==-1){
        perror("Problema leyendo archivo\n");
        close(fd_entrada);
        exit(0);
    }

    //Abrimos archivo salida
    int fd_salida=open(argv[2],O_RDWR);
    if(fd_salida==-1){
        perror("Problema leyendo archivo\n");
        close(fd_entrada);
        close(fd_salida);
        exit(0);
    }
    
    //Obtenemos datos del archivo de entrada
    struct stat stats_entrada,stats_salida;
    if (fstat(fd_entrada, &stats_entrada) == -1) {
        perror("fstat");
        close(fd_entrada);
        close(fd_salida);
        exit(EXIT_FAILURE);
    }

    //Obtenemos datos de archivo de salida
    if (fstat(fd_salida, &stats_salida) == -1) {
        perror("fstat");
        close(fd_entrada);
        close(fd_salida);
        exit(EXIT_FAILURE);
    }    


    //Proyeccion en memoria de entrada
    char *mapa_entrada = mmap(NULL, stats_entrada.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd_entrada, 0);
    if (mapa_entrada == MAP_FAILED) {
        perror("mmap");
        close(fd_entrada);
        close(fd_salida);
        exit(EXIT_FAILURE);
    }

    //Cierro el archivo porque ya no lo necesito, la proyeccion sigue vigente
    close(fd_entrada);


    //Calculo del numero de bytes a ampliar
    int num_bytes_ampliar=0;

    for(int i=0;i<(int)stats_entrada.st_size;i++){
        int n;
        if((n=paso_a_numero(mapa_entrada[i]))!=-1){
            num_bytes_ampliar+=n-1;
            
        }
    }

    printf("Bytes a ampliar por asteriscos: %d\n\n",num_bytes_ampliar);

    //Creamos un buffer compartido entre procesos
    //MAP_ANONYMOUS implica que no es referido a ningún archivo y que ignora fd (lo pusimos a 0 por poner algo)
    //MAP_SHARED proyeccion compartida entre procesos
    char *buffer=mmap(NULL , stats_entrada.st_size+num_bytes_ampliar , PROT_READ | PROT_WRITE , MAP_ANONYMOUS | MAP_SHARED, 0 , 0);
    if(buffer== MAP_FAILED){
        perror("Error con mmap buffer");
        close(fd_salida);
        exit(0);
    }

    //Getión de señales, creamos la estructuras y bloqueamos SIGUSR1 para la sincronización de los procesos
    struct sigaction sa;
    sa.sa_handler = gestion;
    //Creamos una estructura vacía sin señales bloqueadas
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    
    //Añadiendo SIGURS1 a las señales bloqueadas
    if(-1==sigaddset(&sa.sa_mask, SIGUSR1)){
        perror("Error añadiendo SIGUSR1 a la estructura de señales");
        close(fd_salida);
        exit(0);
    }
    //Bloqueando
    if(sigprocmask(SIG_BLOCK, &sa.sa_mask, NULL)==-1){
        perror("Error bloqueando SIGUSR1");
        close(fd_salida);
        exit(0);
    }



    //Creamos al hijo
    pid_t id=fork();

    //comprobamos fallo de fork
    if(id == -1){
        perror("Error con el fork");
        close(fd_salida);
        exit(0);
    }

    //Activamos gestión de señales con la función gestión
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction SIGUSR1");
        close(fd_salida);
        exit(0);
    }

    //Vacío la estructura pero SIGUSR1 aun sigue bloqueada, ya que no hice sigprocmask(SIG_UNBLOCK, &sa.sa_mask, NULL)
    if((sigemptyset(&sa.sa_mask)==-1)){
        perror("Error inicializando estructuras de señales");
        close(fd_salida);
        exit(0);
    }
    /**
     * Mecanismo de sincronización:
     * Cuando el padre termina la primera mitad manda SIGUSR1 al hijo.
     * 
     * El hijo usa sigsuspend(&sa.sa_mask) por lo que se bloquea hasta la llegada de una señal que no esté bloqueada en sa.sa_mask
     * (le vale cualquiera pues la estructura está vacía) y al llegarle la señal empieza con la primer mitad. Así evitamos
     * que el padre mande la señal antes de que el hijo se bloquee, perdiendo la señal; como se busca en pendiente y SIGUSR1
     * está bloqueada siempre se procesará luego de ejecutar sigsuspend. Luego el hijo se bloquea al llegar a la segunda mitad.
     * 
     * Como puede que el padre termine, mandando ambas señales, antes de que el hijo ejecute el sigsuspend(), al no ser SIGUSR1
     * de realtime es como si solo se mandase 1 señal, quedando el hijo bloqueado en el segundo sigsuspend(). Por eso cuando el
     * padre termine, antes de enviar la segunda señal se comprueba que el hijo proceso la primera. No afecta a la simultaneidad
     * dado que el padre ya terminó y solo es para mandar a señal.
     */
    if(id==0){//Hijo
        
        printf("Soy el hijo y mi pid es: %d\n", getpid());

        //Espero a la señal del padre y compruebo que la función se ejecute correctamente
        if (sigsuspend(&sa.sa_mask) == -1) {
            if (errno != EINTR){
                perror("sigsuspend");
                close(fd_salida);
                exit(0);
            }
        }else{
            perror("problemas capturando señal");
            close(fd_salida);
            exit(0);
        }
        //Mando confirmación de que procesé la primera señal
        kill(getppid(),SIGUSR1);

        //Empiezo la substitución, respetando los huecos donde debo substituir
        int mitad=((int)stats_entrada.st_size)/2;
        printf("Soy el hijo y estoy empezando \n");
        int desplazamiento=0;
        int n;
        for(int i=0;i<mitad;i++){
            //printf("Iteración i: %d\n",i);
            if((n=paso_a_numero(mapa_entrada[i]))!=-1){
                for(int j=i;j<i+n;j++){
                    buffer[j+desplazamiento]='*';
                }
                desplazamiento+=n-1;
            }

        }
        
        printf("Soy hijo, termine mitad\n");
        
        //Espero a que el padre termine y me de paso
        if (sigsuspend(&sa.sa_mask) == -1) {
            if (errno != EINTR){
                perror("sigsuspend");
                close(fd_salida);
                exit(0);
            }
        }else{
            perror("problemas capturando señal");
            close(fd_salida);
            exit(0);
        }

        //Hago la segunda mitad
        for(int i=mitad;i<(int)stats_entrada.st_size;i++){
        int n;
        //printf("Iteración i: %d\n",i);
            if((n=paso_a_numero(mapa_entrada[i]))!=-1){
                for(int j=i;j<i+n;j++){
                    buffer[j+desplazamiento]='*';
                }
                desplazamiento+=n-1;
            }
        }
        
        
        printf("Soy hijo, termine segunda mitad\n");
        exit(0);

    }else{//Padre

        printf("Soy el padre y mi pid es: %d\n", getpid());

        
        //Hago la primera mitad no cambiando los espacios donde debe haber asteriscos
        int mitad=((int)stats_salida.st_size)/2;
        int desplazamiento=0;
        int n;

        //Tratamos la primera mitad
        for(int i=0;i<mitad;i++){
        
            if((n=paso_a_numero(mapa_entrada[i]))!=-1){
                //Si es un numero
                desplazamiento+=n-1;
                
            }else{
                buffer[i+desplazamiento]=toupper(mapa_entrada[i]);
            }
           
        }

        //Mandamos señal al hijo para que empiece su ejecución
        kill(id,SIGUSR1);
        printf("Soy el padre y acabe la primera mitad\n");
        

        //Tratamos la siguiente mitad
        for(int i=mitad;i<((int)stats_entrada.st_size);i++){
            if((n=paso_a_numero(mapa_entrada[i]))!=-1){
                //Si es un numero
                desplazamiento+=n-1;
            }else{
                buffer[i+desplazamiento]=toupper(mapa_entrada[i]);
            }
        }
        
        //Esperamos a que el hijo nos confirme que procesó la primera señal para mandarle la segunda
        if (sigsuspend(&sa.sa_mask) == -1) {
            if (errno != EINTR){
                perror("sigsuspend");
                close(fd_salida);
                exit(0);
            }
        }else{
            perror("problemas capturando señal");
            close(fd_salida);
            exit(0);
        }

        kill(id,SIGUSR1);
        printf("Soy padre y Termine\n");

        //Esperamos a que termine para continuar
        wait(NULL);
    }//Fin del if


    int asteriscos=0;
    //Contamos asteriscos
    for(int i=0;i<(int)stats_entrada.st_size+num_bytes_ampliar;i++){
        int n;
        if(buffer[i]=='*'){
            asteriscos++;;
            
        }
    }

    printf("Total asteriscos: %d\n",asteriscos);

    //Creamos la linea del final
    char Linea[50]="\nTotal asteriscos: ";
    char num_ast[10];
    sprintf(num_ast,"%d",asteriscos);
    strcat(Linea,num_ast);

    //Ampliamos el archivo el numero de bytes necesarios
    if (ftruncate(fd_salida, stats_entrada.st_size + num_bytes_ampliar + strlen(Linea)) == -1) {
        perror("ftruncate");
        close(fd_salida);
        exit(0);
    }

    //Proyeccion de memoria de salida
    char *mapa_salida = mmap(NULL, stats_entrada.st_size + num_bytes_ampliar + strlen(Linea), PROT_READ | PROT_WRITE, MAP_SHARED, fd_salida, 0);
    if (mapa_salida == MAP_FAILED) {
        perror("mmap");
        close(fd_salida);
        exit(EXIT_FAILURE);
    }

    //Ampliamos el buffer para contener la linea
    buffer=mremap(buffer,stats_entrada.st_size + num_bytes_ampliar,stats_entrada.st_size + num_bytes_ampliar + strlen(Linea),0);
    if (buffer == MAP_FAILED) {
        perror("mremap");
        close(fd_salida);
        exit(EXIT_FAILURE);
    }

    //Añadimos la linea al buffer
    strcat(buffer,Linea);

    //Copiamos el buffer en el mapa e salida
    memcpy(mapa_salida,buffer,stats_entrada.st_size+num_bytes_ampliar+strlen(Linea));

    //Sincronizamos el mapa con el archivo
    if (msync(mapa_salida, stats_entrada.st_size+num_bytes_ampliar+strlen(Linea), MS_SYNC) == -1) {
        perror("msync");
    }

    //Cerramos todo
    if(-1==munmap(mapa_salida, stats_entrada.st_size+num_bytes_ampliar+strlen(Linea))){
        perror("Problema con el munmap de mapa_salida");
        close(fd_salida);
        exit(0);
    }
    if(-1==munmap(buffer,stats_entrada.st_size+num_bytes_ampliar+strlen(Linea))){
        perror("Problema con el munmap de buffer");
        close(fd_salida);
        exit(0);
    }
    close(fd_salida);
    exit(1);


}

