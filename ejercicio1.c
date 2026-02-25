// Librería de entrada y salida estándar (printf, etc.)
#include <stdio.h>

// Proporciona acceso a fork(), getpid(), etc.
#include <unistd.h>

// Define tipos de datos del sistema (pid_t, etc.)
#include <sys/types.h>

// Permite usar wait()
#include <sys/wait.h>

// Librería estándar (EXIT_SUCCESS, atof, etc.)
#include <stdlib.h>

int main(int argc, char *argv[]) {

    pid_t pid;
    int status;
    double cantidad_gtq;

    printf("\n======== BANCO NACIONAL DE GUATEMALA ========\n\n");

    // ===== VALIDACION DE ARGUMENTOS =====
    if (argc != 2) {
        printf("Error: Debe ingresar una cantidad en Quetzales.\n");
        printf("Uso: ./programa 100\n");
        return EXIT_FAILURE;
    }

    // Convertimos el argumento a número decimal
    cantidad_gtq = atof(argv[1]);

    if (cantidad_gtq <= 0) {
        printf("Error: Debe ingresar un valor numérico mayor a 0.\n");
        return EXIT_FAILURE;
    }

    printf("Cantidad ingresada: %.2f GTQ\n\n", cantidad_gtq);

    // HIJO 1 (USD)
    pid = fork();

    if (pid < 0) {
        printf("Error al crear el proceso hijo 1\n");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // PROCESO HIJO 1
        printf("HIJO 1 - CONVERSIÓN A USD\n");
        printf("Mi PID: %d\n", getpid());
        printf("PID de mi padre: %d\n", getppid());

        double resultado = cantidad_gtq / 7.75;
        printf("Equivalente en USD: %.2f\n\n", resultado);

        exit(EXIT_SUCCESS);
    }

    // HIJO 2 (MXN)
    pid = fork();

    if (pid < 0) {
        printf("Error al crear el proceso hijo 2\n");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // PROCESO HIJO 2
        printf("HIJO 2 - CONVERSIÓN A MXN\n");
        printf("Mi PID: %d\n", getpid());
        printf("PID de mi padre: %d\n", getppid());

        double resultado = cantidad_gtq / 0.39;
        printf("Equivalente en MXN: %.2f\n\n", resultado);

        exit(EXIT_SUCCESS);
    }

    // HIJO 3 (EUR)
    pid = fork();

    if (pid < 0) {
        printf("Error al crear el proceso hijo 3\n");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // PROCESO HIJO 3
        printf("HIJO 3 - CONVERSIÓN A EUR\n");
        printf("Mi PID: %d\n", getpid());
        printf("PID de mi padre: %d\n", getppid());

        double resultado = cantidad_gtq / 8.40;
        printf("Equivalente en EUR: %.2f\n\n", resultado);

        exit(EXIT_SUCCESS);
    }

    // PROCESO PADRE
    printf("PROCESO PADRE\n");
    printf("Mi PID: %d\n\n", getpid());

    // Esperar a los 3 hijos
    for (int i = 0; i < 3; i++) {
        pid_t hijo_terminado = wait(&status);
        printf("PADRE: El hijo con PID=%d ha terminado\n", hijo_terminado);

        if (WIFEXITED(status)) {
            printf("PADRE: Terminó correctamente\n\n");
        }
    }

    printf("PADRE: Todos los procesos hijos finalizaron.\n");
    printf("Finalizando correctamente.\n\n");

    return EXIT_SUCCESS;
}