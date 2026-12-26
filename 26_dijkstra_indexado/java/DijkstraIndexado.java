// Ejemplo 26. Dijkstra con montículo indexado y operación disminuir clave.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

class MonticuloIndexado {
    private final int[] dato;           // vértices ordenados como montículo
    private final int[] pos;            // pos[v]: índice de v; -1 si no está
    private final long[] clave;         // las distancias del algoritmo
    private int tam = 0;

    MonticuloIndexado(long[] clave) {
        this.clave = clave;
        this.dato = new int[clave.length];
        this.pos = new int[clave.length];
        Arrays.fill(pos, -1);
    }

    private boolean menor(int a, int b) {
        return clave[a] != clave[b] ? clave[a] < clave[b] : a < b;
    }

    private void intercambiar(int i, int j) {
        int aux = dato[i];
        dato[i] = dato[j];
        dato[j] = aux;
        pos[dato[i]] = i;
        pos[dato[j]] = j;
    }

    private void subir(int i) {
        while (i > 0 && menor(dato[i], dato[(i - 1) / 2])) {
            intercambiar(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    private void bajar(int i) {
        for (int h = 2 * i + 1; h < tam; h = 2 * i + 1) {
            if (h + 1 < tam && menor(dato[h + 1], dato[h])) h++;
            if (!menor(dato[h], dato[i])) return;
            intercambiar(i, h);
            i = h;
        }
    }

    int tam() { return tam; }
    boolean contiene(int v) { return pos[v] != -1; }
    void claveDisminuida(int v) { subir(pos[v]); }

    void insertar(int v) {
        dato[tam] = v;
        pos[v] = tam;
        subir(tam++);
    }

    int extraer() {
        int v = dato[0];
        intercambiar(0, --tam);
        pos[v] = -1;
        if (tam > 0) bajar(0);
        return v;
    }
}

public class DijkstraIndexado {
    record Arco(int destino, int peso) { }

    private static long semilla = 7;

    static int aleatorio(int limite) {
        semilla = (semilla * 1103515245L + 12345L) % 2147483648L;
        return (int) (semilla / 65536 % limite);
    }

    static List<List<Arco>> grafoGrande(int n, int extra) {
        List<List<Arco>> g = new ArrayList<>(n);
        for (int i = 0; i < n; i++) g.add(new ArrayList<>());
        for (int v = 1; v < n; v++) g.get(v - 1).add(new Arco(v, aleatorio(100) + 1));
        for (int i = 0; i < extra; i++) {
            int u = aleatorio(n);
            int v = aleatorio(n);
            g.get(u).add(new Arco(v, aleatorio(100) + 1));
        }
        return g;
    }

    public static void main(String[] args) {
        final int n = 2000;
        final int extra = 10000;
        List<List<Arco>> g = grafoGrande(n, extra);
        long[] dist = new long[n];
        Arrays.fill(dist, Long.MAX_VALUE);
        MonticuloIndexado m = new MonticuloIndexado(dist);
        int maximo = 0, inserciones = 1, disminuciones = 0;
        dist[0] = 0;
        m.insertar(0);
        while (m.tam() > 0) {
            maximo = Math.max(maximo, m.tam());
            int u = m.extraer();        // nunca hay entradas obsoletas
            for (Arco a : g.get(u)) {
                int v = a.destino();
                if (dist[u] + a.peso() >= dist[v]) continue;
                dist[v] = dist[u] + a.peso();
                if (m.contiene(v)) {
                    m.claveDisminuida(v);
                    disminuciones++;
                } else {
                    m.insertar(v);
                    inserciones++;
                }
            }
        }
        System.out.printf("Grafo de %d vertices y %d arcos%n", n, n - 1 + extra);
        System.out.println("  Suma de distancias: " + Arrays.stream(dist).sum());
        System.out.println("  Tamano maximo del monticulo: " + maximo);
        System.out.println("  Inserciones: " + inserciones);
        System.out.println("  Disminuciones de clave: " + disminuciones);
    }
}
