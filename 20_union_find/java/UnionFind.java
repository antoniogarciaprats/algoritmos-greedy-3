// Ejemplo 20. Conjuntos disjuntos: unión por tamaño y compresión de caminos.
import java.util.Arrays;
import java.util.stream.Collectors;

class Conjuntos {
    private final int[] padre;
    private final int[] tam;            // válido solo en las raíces
    private int componentes;

    Conjuntos(int n) {
        padre = new int[n];
        tam = new int[n];
        componentes = n;
        Arrays.setAll(padre, i -> i);   // cada elemento es su propia raíz
        Arrays.fill(tam, 1);
    }

    int componentes() { return componentes; }

    /** Primera pasada: localiza la raíz. Segunda: cuelga de ella el camino. */
    int buscar(int x) {
        int raiz = x;
        while (padre[raiz] != raiz) raiz = padre[raiz];
        while (padre[x] != raiz) {
            int siguiente = padre[x];
            padre[x] = raiz;
            x = siguiente;
        }
        return raiz;
    }

    /** Devuelve false si ambos elementos ya estaban en el mismo conjunto. */
    boolean unir(int a, int b) {
        int ra = buscar(a);
        int rb = buscar(b);
        if (ra == rb) return false;
        if (tam[ra] < tam[rb]) {
            int aux = ra;
            ra = rb;
            rb = aux;
        }
        padre[rb] = ra;                 // el árbol pequeño cuelga del grande
        tam[ra] += tam[rb];
        componentes--;
        return true;
    }

    @Override public String toString() {
        return Arrays.stream(padre).mapToObj(String::valueOf)
                .collect(Collectors.joining(" ", "padre: ", ""));
    }
}

public class UnionFind {
    public static void main(String[] args) {
        int[][] pares = {{0, 1}, {2, 3}, {1, 3}, {4, 5}, {6, 7}, {5, 7}, {0, 2}, {3, 7}};
        Conjuntos c = new Conjuntos(8);
        for (int[] p : pares) {
            boolean fusion = c.unir(p[0], p[1]);
            System.out.printf("unir(%d, %d): %s, componentes = %d%n", p[0], p[1],
                    fusion ? "fusion" : "sin efecto", c.componentes());
        }
        System.out.println(c);
        System.out.println("buscar(7) = " + c.buscar(7));
        System.out.println(c);
    }
}
