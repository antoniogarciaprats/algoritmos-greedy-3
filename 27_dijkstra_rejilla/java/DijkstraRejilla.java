// Ejemplo 27. Ruta de menor coste en un mapa de casillas (S = salida,
// E = destino, # = muro, cifra = coste de entrar en la casilla).
import java.util.Arrays;
import java.util.Comparator;
import java.util.PriorityQueue;

public class DijkstraRejilla {
    record Entrada(int dist, int casilla) { }

    private static final int[][] MOVIMIENTOS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    static int coste(char casilla) {
        return switch (casilla) {
            case 'S' -> 0;
            case 'E' -> 1;
            default -> casilla - '0';
        };
    }

    public static void main(String[] args) {
        String[] plano = {"S1291111", "1#2#1#91", "11115#21",
                          "9#9#1#11", "2111112#", "1#911#1E"};
        int filas = plano.length;
        int cols = plano[0].length();
        // Cada casilla se identifica con un único entero: fila * cols + columna.
        char[] mapa = String.join("", plano).toCharArray();
        int salida = String.valueOf(mapa).indexOf('S');
        int destino = String.valueOf(mapa).indexOf('E');

        int[] dist = new int[mapa.length];
        int[] previo = new int[mapa.length];
        Arrays.fill(dist, Integer.MAX_VALUE);
        Arrays.fill(previo, -1);
        PriorityQueue<Entrada> cola = new PriorityQueue<>(
                Comparator.comparingInt(Entrada::dist).thenComparingInt(Entrada::casilla));
        dist[salida] = 0;
        cola.add(new Entrada(0, salida));
        while (!cola.isEmpty()) {
            Entrada x = cola.poll();
            if (x.casilla() == destino) break;              // distancia definitiva
            if (x.dist() > dist[x.casilla()]) continue;     // entrada obsoleta
            for (int[] m : MOVIMIENTOS) {
                int f = x.casilla() / cols + m[0];
                int c = x.casilla() % cols + m[1];
                if (f < 0 || f >= filas || c < 0 || c >= cols) continue;
                int k = f * cols + c;
                if (mapa[k] == '#') continue;
                int nueva = x.dist() + coste(mapa[k]);
                if (nueva < dist[k]) {
                    dist[k] = nueva;
                    previo[k] = x.casilla();
                    cola.add(new Entrada(nueva, k));
                }
            }
        }
        if (dist[destino] == Integer.MAX_VALUE) {
            System.out.println("No hay ruta");
            return;
        }
        int pasos = 0;
        for (int k = destino; k != salida; k = previo[k]) {
            if (k != destino) mapa[k] = '*';
            pasos++;
        }
        for (int f = 0; f < filas; f++) System.out.println(new String(mapa, f * cols, cols));
        System.out.printf("Coste minimo: %d en %d pasos%n", dist[destino], pasos);
    }
}
