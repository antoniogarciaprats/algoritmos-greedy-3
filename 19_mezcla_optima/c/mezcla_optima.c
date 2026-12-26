/* Ejemplo 19. Orden óptimo para mezclar ficheros ordenados de dos en dos. */
#include <stdio.h>

#define N 6

static void insertar(int h[], int *tam, int x) {
    int i = (*tam)++;
    for (; i > 0 && x < h[(i - 1) / 2]; i = (i - 1) / 2) h[i] = h[(i - 1) / 2];
    h[i] = x;
}

static int extraer(int h[], int *tam) {
    int minimo = h[0], x = h[--(*tam)], i = 0;
    for (int c = 1; c < *tam; c = 2 * i + 1) {
        if (c + 1 < *tam && h[c + 1] < h[c]) c++;
        if (x <= h[c]) break;
        h[i] = h[c];
        i = c;
    }
    h[i] = x;
    return minimo;
}

int main(void) {
    const int registros[N] = {35, 12, 50, 8, 20, 15};      /* en miles */

    /* Mezcla secuencial: el resultado se combina con el fichero siguiente. */
    int acumulado = registros[0], secuencial = 0;
    for (int i = 1; i < N; i++) {
        acumulado += registros[i];
        secuencial += acumulado;
    }
    printf("Mezcla secuencial: %d mil registros movidos\n", secuencial);

    /* Mezcla voraz: siempre los dos ficheros más pequeños. */
    int h[N], tam = 0, coste = 0;
    for (int i = 0; i < N; i++) insertar(h, &tam, registros[i]);
    while (tam > 1) {
        int a = extraer(h, &tam), b = extraer(h, &tam);
        coste += a + b;
        printf("  %d + %d = %d (acumulado %d)\n", a, b, a + b, coste);
        insertar(h, &tam, a + b);
    }
    printf("Mezcla voraz     : %d mil registros movidos\n", coste);
    return 0;
}
