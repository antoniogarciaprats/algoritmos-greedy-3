// Ejemplo 25. Dijkstra con montículo binario, inserción repetida y caminos.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.PriorityQueue;

public class DijkstraMonticulo {
    record Arco(int destino, int peso) { }
    record Entrada(long dist, int v) { }
    record Resultado(long[] dist, int[] previo, int maximo) { }

    static List<List<Arco>> crearGrafo(int n) {
        List<List<Arco>> g = new ArrayList<>(n);
        for (int i = 0; i < n; i++) g.add(new ArrayList<>());
        return g;
    }

    static Resultado dijkstra(List<List<Arco>> g, int origen) {
        long[] dist = new long[g.size()];
        int[] previo = new int[g.size()];
        Arrays.fill(dist, Long.MAX_VALUE);
        Arrays.fill(previo, -1);
        PriorityQueue<Entrada> cola = new PriorityQueue<>(
                Comparator.comparingLong(Entrada::dist).thenComparingInt(Entrada::v));
        int maximo = 0;
        dist[origen] = 0;
        cola.add(new Entrada(0, origen));
        while (!cola.isEmpty()) {
            maximo = Math.max(maximo, cola.size());
            Entrada x = cola.poll();
            if (x.dist() > dist[x.v()]) continue;       // entrada obsoleta
            for (Arco a : g.get(x.v())) {
                long nueva = x.dist() + a.peso();
                if (nueva < dist[a.destino()]) {
                    dist[a.destino()] = nueva;
                    previo[a.destino()] = x.v();
                    cola.add(new Entrada(nueva, a.destino()));
                }
            }
        }
        return new Resultado(dist, previo, maximo);
    }

    /** Sigue la cadena de predecesores hasta el origen y le da la vuelta. */
    static String camino(int[] previo, int v) {
        StringBuilder sb = new StringBuilder();
        for (; v != -1; v = previo[v]) {
            if (sb.length() > 0) sb.append('-');
            sb.append((char) ('A' + v));
        }
        return sb.reverse().toString();
    }

    private static long semilla = 7;

    static int aleatorio(int limite) {
        semilla = (semilla * 1103515245L + 12345L) % 2147483648L;
        return (int) (semilla / 65536 % limite);
    }

    public static void main(String[] args) {
        int[][] aristas = {
            {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
            {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
        List<List<Arco>> g = crearGrafo(7);
        for (int[] a : aristas) {
            g.get(a[0]).add(new Arco(a[1], a[2]));
            g.get(a[1]).add(new Arco(a[0], a[2]));
        }
        Resultado r = dijkstra(g, 0);
        for (int v = 0; v < g.size(); v++) {
            System.out.printf("%c: %2d  %s%n", 'A' + v, r.dist()[v], camino(r.previo(), v));
        }

        // Grafo dirigido grande: una cadena que lo conecta y arcos al azar.
        final int n = 2000;
        final int extra = 10000;
        g = crearGrafo(n);
        for (int v = 1; v < n; v++) g.get(v - 1).add(new Arco(v, aleatorio(100) + 1));
        for (int i = 0; i < extra; i++) {
            int u = aleatorio(n);
            int v = aleatorio(n);
            g.get(u).add(new Arco(v, aleatorio(100) + 1));
        }
        r = dijkstra(g, 0);
        System.out.printf("Grafo de %d vertices y %d arcos%n", n, n - 1 + extra);
        System.out.println("  Suma de distancias: " + Arrays.stream(r.dist()).sum());
        System.out.println("  Tamano maximo del monticulo: " + r.maximo());
    }
}
