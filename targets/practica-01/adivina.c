/* practica-01: adivina el numero
 *
 * Objetivo de practica PROPIO del re-lab.
 * Codigo original escrito para este laboratorio, sin copiar nada.
 *
 * Reglas del juego:
 *  - El programa elige un numero secreto entre 1 y 100.
 *  - El jugador tiene 7 intentos.
 *  - Despues de cada intento dice si el secreto es mayor o menor.
 *  - La puntuacion empieza en 700 y baja 100 por cada intento usado.
 *  - Si se adivina, muestra los puntos; si no, revela el secreto.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MINIMO 1
#define MAXIMO 100
#define INTENTOS_MAX 7
#define PUNTOS_INICIALES 700
#define COSTO_POR_INTENTO 100

static int elegir_secreto(void)
{
    return (rand() % (MAXIMO - MINIMO + 1)) + MINIMO;
}

static int calcular_puntos(int intentos_usados)
{
    int puntos = PUNTOS_INICIALES - (intentos_usados - 1) * COSTO_POR_INTENTO;
    if (puntos < 0) {
        puntos = 0;
    }
    return puntos;
}

int main(void)
{
    int secreto;
    int intento;
    int i;

    srand((unsigned int)time(NULL));
    secreto = elegir_secreto();

    printf("Adivina el numero secreto entre %d y %d.\n", MINIMO, MAXIMO);
    printf("Tenes %d intentos.\n", INTENTOS_MAX);

    for (i = 1; i <= INTENTOS_MAX; i++) {
        printf("Intento %d: ", i);
        if (scanf("%d", &intento) != 1) {
            printf("Eso no es un numero.\n");
            return 1;
        }
        if (intento < secreto) {
            printf("El secreto es mayor.\n");
        } else if (intento > secreto) {
            printf("El secreto es menor.\n");
        } else {
            printf("Correcto! Lo adivinaste en %d intento(s).\n", i);
            printf("Puntos: %d\n", calcular_puntos(i));
            return 0;
        }
    }

    printf("Se acabaron los intentos. El numero era %d.\n", secreto);
    return 0;
}
