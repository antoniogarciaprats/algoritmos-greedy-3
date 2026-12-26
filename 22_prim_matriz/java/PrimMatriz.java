// Ejemplo 22. Algoritmo de Prim con matriz de adyacencia, O(V^2).
import java.util.Arrays;

public class PrimMatriz {
    private static final int INF = Integer.MAX_VALUE;

    static int[][] crearMatriz(int n, int[][] aristas) {
        int[][] g = new int[n][n];
        for (int[] fila : g) Arrays.fill(fila, INF);
        for (int[] a : aristas) {
            g[a[0]][a[1]] = a[2];
            g[a[1]][a[0]] = a[2];           // no dirigido
        }
        return g;
    }

    public static void main(String[] args) {
        final int n = 7;
        int[][] g = crearMatriz(n, new int[][] {
            {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
            {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}});
        // coste[v]: arista más barata que une v con el árbol; origen[v]: su extremo.
        int[] coste = new int[n];
        int[] origen = new int[n];
        boolean[] enArbol = new boolean[n];
        Arrays.fill(coste, INF);
        Arrays.fill(origen, -1);
        coste[0] = 0;
        int total = 0;

        for (int paso = 0; paso < n; paso++) {
            int u = -1;                     // selección: vértice externo más barato
            for (int v = 0; v < n; v++) {
                if (!enArbol[v] && (u == -1 || coste[v] < coste[u])) u = v;
            }
            if (coste[u] == INF) {
                System.out.println("El grafo no es conexo");
                return;
            }
            enArbol[u] = true;
            total += coste[u];
            if (origen[u] >= 0) {
                System.out.printf("Entra %c por %c-%c (%d)%n",
                        'A' + u, 'A' + origen[u], 'A' + u, coste[u]);
            } else {
                System.out.printf("Entra %c como inicio%n", 'A' + u);
            }
            for (int v = 0; v < n; v++) {
                if (!enArbol[v] && g[u][v] < coste[v]) {
                    coste[v] = g[u][v];
                    origen[v] = u;
                }
            }
        }
        System.out.println("Peso del arbol minimo: " + total);
    }
}
