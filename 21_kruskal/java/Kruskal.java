// Ejemplo 21. Árbol de recubrimiento mínimo con Kruskal y Union-Find.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

public class Kruskal {
    record Arista(int u, int v, int peso) { }

    static class Conjuntos {
        private final int[] padre;
        private final int[] tam;

        Conjuntos(int n) {
            padre = new int[n];
            tam = new int[n];
            Arrays.setAll(padre, i -> i);
            Arrays.fill(tam, 1);
        }

        int buscar(int x) {
            while (padre[x] != x) {
                padre[x] = padre[padre[x]];     // compresión a la mitad
                x = padre[x];
            }
            return x;
        }

        boolean unir(int a, int b) {
            int ra = buscar(a);
            int rb = buscar(b);
            if (ra == rb) return false;         // la arista cerraría un ciclo
            if (tam[ra] < tam[rb]) { int aux = ra; ra = rb; rb = aux; }
            padre[rb] = ra;
            tam[ra] += tam[rb];
            return true;
        }
    }

    public static void main(String[] args) {
        final int n = 7;
        List<Arista> aristas = new ArrayList<>(List.of(
                new Arista(0, 1, 4), new Arista(0, 2, 3), new Arista(1, 2, 5),
                new Arista(1, 3, 6), new Arista(2, 3, 8), new Arista(2, 4, 7),
                new Arista(3, 4, 2), new Arista(3, 5, 9), new Arista(4, 5, 10),
                new Arista(4, 6, 12), new Arista(5, 6, 1)));
        aristas.sort(Comparator.comparingInt(Arista::peso));

        Conjuntos conjuntos = new Conjuntos(n);
        List<Arista> arbol = new ArrayList<>();
        for (Arista a : aristas) {
            if (arbol.size() == n - 1) break;
            boolean aceptada = conjuntos.unir(a.u(), a.v());
            if (aceptada) arbol.add(a);
            System.out.printf("%c-%c (%2d): %s%n", 'A' + a.u(), 'A' + a.v(), a.peso(),
                    aceptada ? "aceptada" : "rechazada, cierra un ciclo");
        }
        if (arbol.size() == n - 1) {
            int total = arbol.stream().mapToInt(Arista::peso).sum();
            System.out.println("Peso del arbol minimo: " + total);
        } else {
            System.out.println("El grafo no es conexo");
        }
    }
}
