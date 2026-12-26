// Ejemplo 28. Los pesos negativos rompen Dijkstra: contraste con Bellman-Ford.
import java.util.Arrays;
import java.util.List;
import java.util.Optional;

public class DijkstraNegativos {
    record Arco(int u, int v, int peso) { }

    private static final int INF = Integer.MAX_VALUE;
    private static final String NOMBRES = "SABC";

    static int[] iniciales(int n) {
        int[] dist = new int[n];
        Arrays.fill(dist, INF);
        dist[0] = 0;
        return dist;
    }

    /** Versión clásica: un vértice fijado no se vuelve a modificar. */
    static int[] dijkstra(List<Arco> arcos, int n) {
        int[] dist = iniciales(n);
        boolean[] fijado = new boolean[n];
        while (true) {
            int u = -1;
            for (int v = 0; v < n; v++) {
                if (!fijado[v] && dist[v] != INF && (u == -1 || dist[v] < dist[u])) u = v;
            }
            if (u == -1) return dist;
            fijado[u] = true;
            for (Arco a : arcos) {
                if (a.u() == u && !fijado[a.v()] && dist[u] + a.peso() < dist[a.v()]) {
                    dist[a.v()] = dist[u] + a.peso();
                }
            }
        }
    }

    /** Relaja todos los arcos n-1 veces; si aún mejora, hay un ciclo negativo. */
    static Optional<int[]> bellmanFord(List<Arco> arcos, int n) {
        int[] dist = iniciales(n);
        for (int ronda = 1; ronda <= n; ronda++) {
            boolean cambio = false;
            for (Arco a : arcos) {
                if (dist[a.u()] != INF && dist[a.u()] + a.peso() < dist[a.v()]) {
                    dist[a.v()] = dist[a.u()] + a.peso();
                    cambio = true;
                }
            }
            if (!cambio) return Optional.of(dist);
        }
        return Optional.empty();
    }

    static String texto(int[] dist) {
        StringBuilder sb = new StringBuilder();
        for (int v = 0; v < dist.length; v++) {
            sb.append(' ').append(NOMBRES.charAt(v)).append('=').append(dist[v]);
        }
        return sb.toString();
    }

    static void probar(String titulo, Arco... arcos) {
        int n = NOMBRES.length();
        System.out.println(titulo);
        System.out.println("  Dijkstra    :" + texto(dijkstra(List.of(arcos), n)));
        System.out.println("  Bellman-Ford:" + bellmanFord(List.of(arcos), n)
                .map(DijkstraNegativos::texto)
                .orElse(" hay un ciclo de peso negativo"));
    }

    public static void main(String[] args) {
        probar("Pesos no negativos", new Arco(0, 1, 2), new Arco(0, 2, 5),
                new Arco(2, 1, 4), new Arco(1, 3, 3));
        probar("Arco B-A de peso -4", new Arco(0, 1, 2), new Arco(0, 2, 5),
                new Arco(2, 1, -4), new Arco(1, 3, 3));
        probar("Con el ciclo A-C-B-A de peso -2", new Arco(0, 1, 2), new Arco(0, 2, 5),
                new Arco(2, 1, -4), new Arco(1, 3, 3), new Arco(3, 2, -1));
    }
}
