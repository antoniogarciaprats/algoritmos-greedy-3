/* Ejemplo 23. Prim con listas de adyacencia y montículo binario. */
#include <stdbool.h>
#include <stdio.h>

#define V 7
#define E 11

typedef struct { int destino, peso, siguiente; } Arco;      /* listas en vector */
typedef struct { int peso, v, origen; } Entrada;

static int menor(Entrada a, Entrada b) {
    if (a.peso != b.peso) return a.peso < b.peso;
    if (a.v != b.v) return a.v < b.v;
    return a.origen < b.origen;
}

static void insertar(Entrada h[], int *tam, Entrada x) {
    int i = (*tam)++;
    for (; i > 0 && menor(x, h[(i - 1) / 2]); i = (i - 1) / 2) h[i] = h[(i - 1) / 2];
    h[i] = x;
}

static Entrada extraer(Entrada h[], int *tam) {
    Entrada minimo = h[0], x = h[--(*tam)];
    int i = 0;
    for (int c = 1; c < *tam; c = 2 * i + 1) {
        if (c + 1 < *tam && menor(h[c + 1], h[c])) c++;
        if (!menor(h[c], x)) break;
        h[i] = h[c];
        i = c;
    }
    h[i] = x;
    return minimo;
}

int main(void) {
    const int e[E][3] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
                         {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    Arco arco[2 * E];
    int cabeza[V], num = 0;
    for (int v = 0; v < V; v++) cabeza[v] = -1;
    for (int i = 0; i < E; i++) {               /* cada arista genera dos arcos */
        arco[num] = (Arco){e[i][1], e[i][2], cabeza[e[i][0]]};
        cabeza[e[i][0]] = num++;
        arco[num] = (Arco){e[i][0], e[i][2], cabeza[e[i][1]]};
        cabeza[e[i][1]] = num++;
    }

    Entrada h[2 * E + 1];                       /* cada arco entra una vez como mucho */
    int tam = 0, total = 0, dentro = 0, obsoletas = 0;
    bool en_arbol[V] = {false};
    insertar(h, &tam, (Entrada){0, 0, -1});
    while (tam > 0 && dentro < V) {
        Entrada x = extraer(h, &tam);
        if (en_arbol[x.v]) {                    /* entrada obsoleta: se ignora */
            obsoletas++;
            continue;
        }
        en_arbol[x.v] = true;
        dentro++;
        total += x.peso;
        if (x.origen >= 0) {
            printf("Entra %c por %c-%c (%d)\n", 'A' + x.v, 'A' + x.origen, 'A' + x.v, x.peso);
        } else {
            printf("Entra %c como inicio\n", 'A' + x.v);
        }
        for (int a = cabeza[x.v]; a != -1; a = arco[a].siguiente) {
            if (!en_arbol[arco[a].destino]) {
                insertar(h, &tam, (Entrada){arco[a].peso, arco[a].destino, x.v});
            }
        }
    }
    if (dentro < V) printf("El grafo no es conexo\n");
    printf("Peso del arbol minimo: %d\n", total);
    printf("Entradas obsoletas: %d, sin procesar: %d\n", obsoletas, tam);
    return 0;
}
