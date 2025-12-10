//Estructuras y constantes necesarias para el juego
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <string.h>

#define MAX_JUGADORES 10
#define MAX_PUNTOS 7.5

typedef struct {
    int id;
    float puntos;
    int plantado;
    int abandonado;
} Jugador;

typedef struct {
    int id;
    float valor;
} Carta;


//Funciones para simular el reparto de cartas, determinamos su valor aleatoriamente.
float obtener_valor_carta() {
    int numero = rand() % 10 + 1;
    if (numero > 7) return 0.5; // Sota, Caballo, Rey valen 0.5
    return (float)numero;
}

Carta repartir_carta(int id) {
    Carta carta;
    carta.id = id;
    carta.valor = obtener_valor_carta();
    return carta;
}


//Proceso jugados, Cada jugador recibe cartas y decide su acción: pedir más, plantarse o abandonar
void proceso_jugador(int pipe_fd[2], int id) {
    close(pipe_fd[1]); // Cerrar escritura en pipe para el jugador
    Jugador jugador;
    jugador.id = id;
    jugador.puntos = 0.0;
    jugador.plantado = 0;
    jugador.abandonado = 0;

    while (1) {
        Carta carta;
        read(pipe_fd[0], &carta, sizeof(Carta));

        if (carta.valor == -1) break; // Señal de terminar
        jugador.puntos += carta.valor;

        if (jugador.puntos > MAX_PUNTOS) {
            jugador.abandonado = 1;
            break;
        } else {
            // Estrategia de juego simple
            if (jugador.puntos >= 5.5) {
                jugador.plantado = 1;
                break;
            }
        }

        // Escribir estado actual al servidor
        write(pipe_fd[0], &jugador, sizeof(Jugador));
    }

    // Escribir estado final al servidor
    write(pipe_fd[0], &jugador, sizeof(Jugador));
    close(pipe_fd[0]);
}

//Proceso iniciar juego,El servidor controla el flujo del juego y comunica con los jugadores
void iniciar_juego(int num_jugadores) {
    int pipe_fd[MAX_JUGADORES][2];
    pid_t pids[MAX_JUGADORES];
    Jugador jugadores[MAX_JUGADORES];
    int jugadores_activos = num_jugadores;

    for (int i = 0; i < num_jugadores; i++) {
        if (pipe(pipe_fd[i]) == -1) {
            perror("Error creando pipe");
            exit(EXIT_FAILURE);
        }
        pids[i] = fork();

        if (pids[i] == -1) {
            perror("Error al hacer fork");
            exit(EXIT_FAILURE);
        } else if (pids[i] == 0) { // Proceso hijo
            close(pipe_fd[i][0]); // Cerrar lectura en pipe para el jugador
            proceso_jugador(pipe_fd[i], i);
            exit(0);
        } else { // Proceso padre
            close(pipe_fd[i][1]); // Cerrar escritura en pipe para el servidor
        }
    }

    srand(time(NULL));

    while (jugadores_activos > 0) {
        for (int i = 0; i < num_jugadores; i++) {
            if (jugadores[i].plantado || jugadores[i].abandonado) continue;

            Carta carta = repartir_carta(i);
            write(pipe_fd[i][1], &carta, sizeof(Carta));
            read(pipe_fd[i][0], &jugadores[i], sizeof(Jugador));

            if (jugadores[i].plantado || jugadores[i].abandonado) {
                jugadores_activos--;
            }
        }
    }

    for (int i = 0; i < num_jugadores; i++) {
        Carta fin;
        fin.valor = -1;
        write(pipe_fd[i][1], &fin, sizeof(Carta));
    }

    // Determinar el ganador
    Jugador ganador;
    ganador.puntos = 0.0;

    for (int i = 0; i < num_jugadores; i++) {
        if (!jugadores[i].abandonado && jugadores[i].puntos > ganador.puntos && jugadores[i].puntos <= MAX_PUNTOS) {
            ganador = jugadores[i];
        }
    }

    // Mostrar resultados
    printf("Jugador %d ha ganado con %.2f puntos.\n", ganador.id, ganador.puntos);
    printf("Estado final de los jugadores:\n");
    for (int i = 0; i < num_jugadores; i++) {
        printf("Jugador %d: Puntos = %.2f, Plantado = %d, Abandonado = %d\n", jugadores[i].id, jugadores[i].puntos, jugadores[i].plantado, jugadores[i].abandonado);
    }
}

//Funcion main, función principal que gestiona la ejecución del programa.
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s N\n", argv[0]);
        exit(1);
    }

    int num_jugadores = atoi(argv[1]);
    if (num_jugadores < 1 || num_jugadores > MAX_JUGADORES) {
        fprintf(stderr, "Número de jugadores debe ser entre 1 y %d.\n", MAX_JUGADORES);
        exit(1);
    }

    iniciar_juego(num_jugadores);
    return 0;
}
