// Ejemplo 23. Prim con listas de adyacencia y montículo binario.
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.PriorityQueue;

public class PrimMonticulo {
    record Arco(int destino, int peso) { }
    record Entrada(int peso, int v, int origen) { }

    static List<List<Arco>> crearGrafo(int n, int[][] aristas) {
        List<List<Arco>> g = new ArrayList<>();
        for (int i = 0; i < n; i++) g.add(new ArrayList<>());
        for (int[] a : aristas) {           // cada arista genera dos arcos
            g.get(a[0]).add(new Arco(a[1], a[2]));
            g.get(a[1]).add(new Arco(a[0], a[2]));
        }
        return g;
    }

    public static void main(String[] args) {
        final int n = 7;
        List<List<Arco>> g = crearGrafo(n, new int[][] {
            {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
            {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}});

        PriorityQueue<Entrada> cola = new PriorityQueue<>(
                Comparator.comparingInt(Entrada::peso)
                        .thenComparingInt(Entrada::v)
                        .thenComparingInt(Entrada::origen));
        boolean[] enArbol = new boolean[n];
        int total = 0, dentro = 0, obsoletas = 0;
        cola.add(new Entrada(0, 0, -1));
        while (!cola.isEmpty() && dentro < n) {
            Entrada x = cola.poll();
            if (enArbol[x.v()]) {           // entrada obsoleta: se ignora
                obsoletas++;
                continue;
            }
            enArbol[x.v()] = true;
            dentro++;
            total += x.peso();
            if (x.origen() >= 0) {
                System.out.printf("Entra %c por %c-%c (%d)%n",
                        'A' + x.v(), 'A' + x.origen(), 'A' + x.v(), x.peso());
            } else {
                System.out.printf("Entra %c como inicio%n", 'A' + x.v());
            }
            for (Arco a : g.get(x.v())) {
                if (!enArbol[a.destino()]) cola.add(new Entrada(a.peso(), a.destino(), x.v()));
            }
        }
        if (dentro < n) System.out.println("El grafo no es conexo");
        System.out.println("Peso del arbol minimo: " + total);
        System.out.printf("Entradas obsoletas: %d, sin procesar: %d%n", obsoletas, cola.size());
    }
}
