/* Ejemplo 21. Árbol de recubrimiento mínimo con Kruskal y Union-Find. */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define V 7

typedef struct { int u, v, peso; } Arista;

static int padre[V], tam[V];

static int buscar(int x) {
    while (padre[x] != x) {
        padre[x] = padre[padre[x]];     /* compresión a la mitad */
        x = padre[x];
    }
    return x;
}

static bool unir(int a, int b) {
    a = buscar(a);
    b = buscar(b);
    if (a == b) return false;           /* la arista cerraría un ciclo */
    if (tam[a] < tam[b]) { int aux = a; a = b; b = aux; }
    padre[b] = a;
    tam[a] += tam[b];
    return true;
}

static int por_peso(const void *a, const void *b) {
    const Arista *x = a, *y = b;
    return (x->peso > y->peso) - (x->peso < y->peso);
}

int main(void) {
    Arista e[] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 5},  {1, 3, 6},  {2, 3, 8}, {2, 4, 7},
                  {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    const size_t m = sizeof e / sizeof e[0];
    int elegidas = 0, total = 0;

    for (int i = 0; i < V; i++) { padre[i] = i; tam[i] = 1; }
    qsort(e, m, sizeof e[0], por_peso);
    for (size_t i = 0; i < m && elegidas < V - 1; i++) {
        bool aceptada = unir(e[i].u, e[i].v);
        if (aceptada) {
            elegidas++;
            total += e[i].peso;
        }
        printf("%c-%c (%2d): %s\n", 'A' + e[i].u, 'A' + e[i].v, e[i].peso,
               aceptada ? "aceptada" : "rechazada, cierra un ciclo");
    }
    if (elegidas == V - 1) {
        printf("Peso del arbol minimo: %d\n", total);
    } else {
        printf("El grafo no es conexo\n");
    }
    return 0;
}
