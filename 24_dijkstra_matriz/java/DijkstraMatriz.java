// Ejemplo 24. Algoritmo de Dijkstra con matriz de adyacencia, O(V^2).
import java.util.Arrays;

public class DijkstraMatriz {
    private static final int INF = Integer.MAX_VALUE;

    public static void main(String[] args) {
        final int n = 7;
        int[][] aristas = {
            {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
            {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
        int[][] g = new int[n][n];
        for (int[] fila : g) Arrays.fill(fila, INF);
        for (int[] a : aristas) {
            g[a[0]][a[1]] = a[2];
            g[a[1]][a[0]] = a[2];
        }

        int[] dist = new int[n];
        boolean[] fijado = new boolean[n];
        Arrays.fill(dist, INF);
        dist[0] = 0;
        for (int paso = 0; paso < n; paso++) {
            int u = -1;                     // selección: no fijado más cercano
            for (int v = 0; v < n; v++) {
                if (!fijado[v] && (u == -1 || dist[v] < dist[u])) u = v;
            }
            if (dist[u] == INF) break;      // el resto es inalcanzable
            fijado[u] = true;
            StringBuilder cambios = new StringBuilder();
            for (int v = 0; v < n; v++) {   // relajación de los arcos u-v
                if (!fijado[v] && g[u][v] != INF && dist[u] + g[u][v] < dist[v]) {
                    dist[v] = dist[u] + g[u][v];
                    cambios.append(String.format(" %c=%d", 'A' + v, dist[v]));
                }
            }
            System.out.printf("Fija %c (%2d):%s%n", 'A' + u, dist[u], cambios);
        }
        StringBuilder resumen = new StringBuilder("Distancias desde A:");
        for (int v = 0; v < n; v++) resumen.append(String.format(" %c=%d", 'A' + v, dist[v]));
        System.out.println(resumen);
    }
}
