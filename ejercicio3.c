// Librería de entrada y salida estándar (printf, etc.)
#include <stdio.h>

// Proporciona acceso a fork(), getpid(), execvp(), etc.
#include <unistd.h>

// Define tipos de datos del sistema (pid_t, etc.)
#include <sys/types.h>

// Permite usar wait()
#include <sys/wait.h>

// Librería estándar (EXIT_SUCCESS, EXIT_FAILURE)
#include <stdlib.h>

int main(int argc, char *argv[]) {

    pid_t pid;
    int status;

    printf("\n======== VERIFICACIÓN DE DIRECTORIO ========\n\n");

    // ===== VALIDACION DE ARGUMENTO =====
    if (argc != 2) {
        printf("Error: Debe ingresar la ruta de un directorio.\n");
        printf("Uso: ./programa /home/usuario\n");
        return EXIT_FAILURE;
    }

    printf("Directorio recibido: %s\n\n", argv[1]);

    // CREACION DEL PROCESO HIJO =====
    pid = fork();

    if (pid < 0) {
        printf("Error: No se pudo crear el proceso hijo.\n");
        return EXIT_FAILURE;
    }

    else if (pid == 0) {

        // PROCESO HIJO

        printf("=== HIJO - LISTADO DEL DIRECTORIO ===\n");
        printf("Mi PID: %d\n", getpid());
        printf("PID de mi padre: %d\n\n", getppid());

        // Argumentos para exec()
        char *args[] = { "ls", "-l", argv[1], NULL };

        // Reemplaza el proceso hijo por el comando ls -l <directorio>
        execvp("ls", args);

        // Si exec() falla
        printf("Error: No se pudo ejecutar el comando ls.\n");
        printf("Verifique que el directorio exista.\n");

        exit(EXIT_FAILURE);
    }

    else {
        
        // PROCESO PADRE

        printf("=== PROCESO PADRE ===\n");
        printf("Mi PID: %d\n\n", getpid());

        pid_t hijo_terminado = wait(&status);

        printf("\nPADRE: El hijo con PID=%d ha terminado\n", hijo_terminado);

        if (WIFEXITED(status)) {

            int codigo = WEXITSTATUS(status);

            if (codigo == EXIT_SUCCESS) {
                printf("PADRE: El listado del directorio se ejecutó correctamente (EXIT_SUCCESS)\n");
            }
            else if (codigo == EXIT_FAILURE) {
                printf("PADRE: Ocurrió un error al listar el directorio (EXIT_FAILURE)\n");
            }
            else {
                printf("PADRE: El hijo terminó con código %d\n", codigo);
            }
        }
        else {
            printf("PADRE: El hijo terminó de manera anormal.\n");
        }

        printf("PADRE: Proceso finalizado.\n\n");
    }

    return EXIT_SUCCESS;
}