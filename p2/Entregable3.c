#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <math.h>
#include <string.h>
#include <sys/time.h>

double medir_overhead();

int main(int argc, char *argv[]){
    //========================Apertura de Archivos=======================

    FILE *fp;
    // Usamos "w" para crear o limpiar los archivos al inicio
    fp = fopen("datos.txt", "w");
    if(fp == NULL){
        perror("Error abrir el archivo datos.txt");
        exit(EXIT_FAILURE);
    }


    //========================Apertura de Archivos=======================
    
    // =======================Validación de Argumentos=======================
    if (argc < 3) {
        printf("Uso: %s N P\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int N = atoi(argv[1]);
    if (N <= 0) {
        printf("Error, N debe ser mayor a 0\n");
        exit(EXIT_FAILURE);
    }
    int P = atoi(argv[2]);
    if (P <= 0) {
        printf("Error, P debe ser mayor a 0\n");
        exit(EXIT_FAILURE);
    }
    // =======================Validación de Argumentos=======================

    struct timeval start, end;
    double overhead = medir_overhead();
    printf("Overhead promedio gettimeofday(): %.6f microsegundos\n", overhead);

    pid_t *p; // Array de PIDs para los procesos hijos.
    pid_t  p_2=fork(); //Proceso para el cálculo completo de los N números.
    
    //========================Creación de Procesos por el Padre=======================
    //PROCESO PADRE
    if(p_2 > 0){
        p=(pid_t*)malloc(P*sizeof(pid_t));
        if (p == NULL) {
        perror("Error al reservar memoria");
        exit(EXIT_FAILURE);
        }

        for(int i=0;i<P;i++){
            //ERROR AL CREAR HIJO
            if((p[i] = fork()) < 0){
                perror("Error en fork");
                exit(-1);
            }

            //PROCESO HIJO
            if(p[i]==0){ 
                //=-=-=-=-=-=-=-=-=-=-=-=-==-Cálculo de inicio y fin de cada hijo y Calculo de la Tangente de la Raiz-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                int inicio, fin;
                inicio = (N/P)*i+1;
                if(i == P - 1) fin = N;
                else fin = (N/P)*(i+1);
                int num_elementos = fin - inicio + 1;

                double suma=0.00;

                FILE *fp;
                fp = fopen("datos.txt", "a"); // Abrimos en modo "a" (Append) para añadir al final del archivo
                if(fp == NULL){
                    printf("PID: %d: Error abrir el archivo", getpid());
                    exit(EXIT_FAILURE);
                }

                gettimeofday(&start, NULL); // Inicio de la medición

                for(int j=(N/P)*i+1;j<=fin;j++){
                    double resultado = tan(sqrt((double)j));
                    suma += resultado;
                }
                
                gettimeofday(&end, NULL); // Fin de la medición
                double media_p=suma/num_elementos; // suma/num_elementos porque corresponde al número de elementos procesados por este hijo
                

                double total = (end.tv_sec - start.tv_sec) * 1e6 +
                                (end.tv_usec - start.tv_usec) - 2*overhead; // Tiempo total en microsegundos, restando el overhead de las dos llamadas a gettimeofday
                fprintf(fp, "=-=-=-=-==-=-=-=-=-= PID: %d, i: %d, Media: %lf, Tamaño: %d, Tiempo total: %.6f microsegundos =-=-=-=-==-=-=-=-=-=\n", getpid(), i, media_p, num_elementos, total);
                printf("Hijo %d (PID: %d): media parcial = %.10lf\n", i, getpid(), media_p);

                fclose(fp);
                exit(0);
                //=-=-=-=-=-=-=-=-=-=-=-=-==-Cálculo de inicio y fin de cada hijo y Calculo de la Tangente de la Raiz-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            }            
        }

        // Padre espera hijos
        for (int i = 0; i < P; i++) {
            wait(NULL);
        }

        //=--=-=-=-=-=-=-=-=-=-=-=-=-=-= P + 1 proceso para la media =-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        pid_t pid_media=fork(); // Proceso hijo P + 1
        double suma_ponderada=0;
        int tam_bloque;
        double num;
        if(pid_media == 0){ // Proceso hijo P+1: calcula la media a partir de los resultados parciales
            
            FILE *fp;
            fp = fopen("datos.txt", "a+"); // Abrimos para lectura y escritura, creando el archivo si no existe
            if(fp == NULL){
                printf("Error abrir el archivo");
                exit(EXIT_FAILURE);
            }

            rewind(fp); // Volvemos al inicio del archivo para leer desde el principio

            // Leemos todas las líneas del archivo y sumamos los resultados
            char linea[256];
            gettimeofday(&start, NULL);
            while (fgets(linea, sizeof(linea), fp)) {
                if (sscanf(linea, "=-=-=-=-==-=-=-=-=-= PID: %*d, i: %*d, Media: %lf, Tamaño: %d", &num, &tam_bloque) == 2) //
                    suma_ponderada += num * tam_bloque; // Sumamos la media parcial multiplicada por el tamaño del bloque
            }
            gettimeofday(&end, NULL);

            double media_p1 = suma_ponderada/N; // Calculamos la media global dividiendo entre N
            double total = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec) - 2*overhead; // Tiempo total en microsegundos, restando el overhead de las dos llamadas a gettimeofday

            fprintf(fp, "P+1,media : %.10lf, Tiempo total: %.6f microsegundos\n", media_p1,total);
            printf("\nProceso P+1 (PID: %d): Media global: %lf\n", getpid(), media_p1);

            // Escribimos la media al final del archivo
            fseek(fp, 0, SEEK_END);
            fprintf(fp, "\nMedia global: %lf\n", media_p1);
            fclose(fp);
            exit(0);
        } else if(pid_media > 0) waitpid(pid_media, NULL, 0);  // Padre espera al proceso P + 1
        //=--=-=-=-=-=-=-=-=-=-=-=-=-=-= P + 1 proceso para la media =-=-=-=-=-=-=-=-=-=-=-=-=-=-=

        waitpid(p_2, NULL, 0); // Padre espera al proceso P + 2

        // =-=-=-=-=-=-=-=-=-=-=-=-=-=- Comparación final por el padre -=-=-=-=-=-=-=-=-=-=-=-=-=-=
        FILE *fp_final = fopen("datos.txt", "r"); // Abrimos en modo lectura para obtener la media calculada por P+1
        if(fp_final == NULL){
            printf("Error abrir datos.txt para comparación final\n");
            exit(EXIT_FAILURE);
        }

        double media_paralela = 0.0, media_completa = 0.0;
        char linea[256];
        while(fgets(linea, sizeof(linea), fp_final)){
            if(strstr(linea, "Media global") != NULL)
                sscanf(linea, "Media global: %lf", &media_paralela);
        }
        fclose(fp_final);

        FILE *fp_total = fopen("datos.txt", "r"); // Abrimos en modo lectura para obtener la media calculada por P+2
        if(fp_total != NULL){
            while(fgets(linea, sizeof(linea), fp_total)){
                if(strstr(linea, "media :") != NULL)
                    sscanf(linea, "media : %lf", &media_completa);
            }
            fclose(fp_total);
        }

        double diferencia = fabs(media_paralela - media_completa); // Valor absoluto de la diferencia
        printf("\n============================================\n");
        printf("Media (P+1): %.10lf\n", media_paralela);
        printf("Media (P+2): %.10lf\n", media_completa);
        printf("Diferencia: %.10lf\n", diferencia);
        printf("============================================\n");


        //Mostrar tiempos de ejecución de todos los hijos
        printf("\n--- Tiempos de ejecución registrados ---\n");
        fp_final = fopen("datos.txt", "r");
        if(fp_final){
            while(fgets(linea, sizeof(linea), fp_final)){
                if(strstr(linea, "Tiempo total") != NULL)
                    printf("%s", linea);
            }
            fclose(fp_final);
        }

        free(p);
        // =-=-=-=-=-=-=-=-=-=-=-=-=-=- Comparación final por el padre -=-=-=-=-=-=-=-=-=-=-=-=-=-=
    }

    

    //========================Creación de Procesos por el Padre=======================

    //======================== P + 2 Proceso para Cálculo Completo para los N números =======================
    else{
        FILE *fp;
        fp = fopen("datos.txt", "a+"); // Abrimos para lectura y escritura, creando el archivo si no existe
        if(fp == NULL){
            printf("Error abrir el archivo");
            exit(EXIT_FAILURE);
        }

        double suma_p2=0.0;
        double media_p2=0.0;
        gettimeofday(&start, NULL);
        for(int i=1;i<=N;i++){
            suma_p2+=tan(sqrt((double)i));
            //fprintf(fp,"%lf\n",tan(sqrt((double)i)));
        }
        media_p2=suma_p2/N;
        gettimeofday(&end, NULL);

        double total = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec) - 2*overhead; // Tiempo total en microsegundos, restando el overhead de las dos llamadas a gettimeofday
        //sleep(4);
        fprintf(fp, "P+2 media : %.10lf, Tiempo total: %.6f microsegundos\n", media_p2, total);
        printf("Proceso P+2 (PID: %d): media completa = %.10lf\n", getpid(), media_p2);
        fclose(fp);
        exit(0);
    }
    //======================== P + 2 Proceso para Cálculo Completo para los N números =======================
    return 0;
}

double medir_overhead() {
    struct timeval t1, t2;
    int N = 100; // Numero de iteraciones para promediar. Cuanto más iteraciones, más preciso.
    gettimeofday(&t1, NULL); // Inicio de la medición
    struct timeval tmp; // Variable temporal
    for (int i = 0; i < N; i++) {
        gettimeofday(&tmp, NULL); // Llamada a medir. La ejecutamos aquí así hacemos varios registros del tiempo.
    }
    gettimeofday(&t2, NULL); // Fin de la medición. Hicimos varias llamadas antes para sacar el promedio de (fin - inicio)/N.
    double total = (t2.tv_sec - t1.tv_sec) * 1e6 +
                   (t2.tv_usec - t1.tv_usec);
    return total / N;
}
