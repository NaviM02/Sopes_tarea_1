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

    pid_t pid1, pid2;
    int status;
    double ingreso_total;

    printf("\n======= CIERRE DE CAJA - ABARROTERÍA =========\n\n");

    // VALIDACION DE ARGUMENTO
    if (argc != 2) {
        printf("Error: Debe ingresar el ingreso total del día.\n");
        printf("Uso: ./programa 300.00\n");
        return EXIT_FAILURE;
    }

    ingreso_total = atof(argv[1]);

    if (ingreso_total <= 0) {
        printf("Error: El ingreso debe ser mayor a 0.\n");
        return EXIT_FAILURE;
    }

    printf("Ingreso total del día: Q%.2f\n\n", ingreso_total);

    // REGISTRO ACADÉMICO 201930708
    int d1 = 2;
    int d2 = 1; // 0 convertido a 1
    int d3 = 1;
    int d4 = 9;

    double sueldo = 85.0 * d1;
    double electricidad = 40.0 * d2;
    double agua = 15.0 * d3;
    double renta = 60.0 * d4;

    double gastos_totales = sueldo + electricidad + agua + renta;

    // HIJO 1 - Calculo de gastos operativos

    pid1 = fork();

    if (pid1 < 0) {
        printf("Error al crear el hijo 1\n");
        return EXIT_FAILURE;
    }

    if (pid1 == 0) {
        printf("HIJO 1 - GASTOS OPERATIVOS\n");
        printf("Mi PID: %d\n", getpid());
        printf("PID de mi padre: %d\n\n", getppid());

        printf("Sueldo empleado: Q%.2f\n", sueldo);
        printf("Electricidad: Q%.2f\n", electricidad);
        printf("Agua estimada: Q%.2f\n", agua);
        printf("Renta del local: Q%.2f\n", renta);
        printf("----------------------------------\n");
        printf("Total gastos operativos: Q%.2f\n\n", gastos_totales);

        exit(EXIT_SUCCESS);
    }

    // HIJO 2 - Calculo de ganancia neta

    pid2 = fork();

    if (pid2 < 0) {
        printf("Error al crear el hijo 2\n");
        return EXIT_FAILURE;
    }

    if (pid2 == 0) {
        printf("HIJO 2 - GANANCIA NETA\n");
        printf("Mi PID: %d\n", getpid());
        printf("PID de mi padre: %d\n\n", getppid());

        double ganancia = ingreso_total - gastos_totales;

        printf("Ganancia neta: Q%.2f\n", ganancia);

        if (ganancia > 0) {
            printf("Estado del día: RENTABLE\n\n");
            exit(EXIT_SUCCESS);
        } else {
            printf("Estado del día: CON PÉRDIDA\n\n");
            exit(EXIT_FAILURE);
        }
    }

    // PROCESO PADRE

    printf("PROCESO PADRE\n");
    printf("Mi PID: %d\n\n", getpid());

    for (int i = 0; i < 2; i++) {
        pid_t hijo_terminado = wait(&status);

        printf("PADRE: El hijo con PID=%d ha terminado\n", hijo_terminado);

        if (WIFEXITED(status)) {
            int codigo = WEXITSTATUS(status);

            if (codigo == EXIT_SUCCESS) {
                printf("PADRE: El hijo terminó con EXIT_SUCCESS\n\n");
            } else if (codigo == EXIT_FAILURE) {
                printf("PADRE: El hijo terminó con EXIT_FAILURE\n\n");
                printf("PADRE: Se registraron pérdidas en el día.\n");
            }
        }
    }

    printf("PADRE: Cierre de caja finalizado.\n\n");

    return EXIT_SUCCESS;
}