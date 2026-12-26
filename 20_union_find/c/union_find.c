/* Ejemplo 20. Conjuntos disjuntos: unión por tamaño y compresión de caminos. */
#include <stdbool.h>
#include <stdio.h>

#define N 8

typedef struct {
    int padre[N];
    int tam[N];                     /* válido solo en las raíces */
    int componentes;
} Conjuntos;

static void crear(Conjuntos *c) {
    for (int i = 0; i < N; i++) { c->padre[i] = i; c->tam[i] = 1; }
    c->componentes = N;
}

/* Primera pasada: localiza la raíz. Segunda: cuelga de ella todo el camino. */
static int buscar(Conjuntos *c, int x) {
    int raiz = x;
    while (c->padre[raiz] != raiz) raiz = c->padre[raiz];
    while (c->padre[x] != raiz) {
        int siguiente = c->padre[x];
        c->padre[x] = raiz;
        x = siguiente;
    }
    return raiz;
}

/* Devuelve false si ambos elementos ya estaban en el mismo conjunto. */
static bool unir(Conjuntos *c, int a, int b) {
    a = buscar(c, a);
    b = buscar(c, b);
    if (a == b) return false;
    if (c->tam[a] < c->tam[b]) { int aux = a; a = b; b = aux; }
    c->padre[b] = a;                /* el árbol pequeño cuelga del grande */
    c->tam[a] += c->tam[b];
    c->componentes--;
    return true;
}

static void mostrar(const Conjuntos *c) {
    printf("padre:");
    for (int i = 0; i < N; i++) printf(" %d", c->padre[i]);
    printf("\n");
}

int main(void) {
    const int pares[][2] = {{0, 1}, {2, 3}, {1, 3}, {4, 5}, {6, 7}, {5, 7}, {0, 2}, {3, 7}};
    Conjuntos c;
    crear(&c);
    for (size_t i = 0; i < sizeof pares / sizeof pares[0]; i++) {
        int a = pares[i][0], b = pares[i][1];
        bool fusion = unir(&c, a, b);
        printf("unir(%d, %d): %s, componentes = %d\n", a, b,
               fusion ? "fusion" : "sin efecto", c.componentes);
    }
    mostrar(&c);
    printf("buscar(7) = %d\n", buscar(&c, 7));
    mostrar(&c);
    return 0;
}
