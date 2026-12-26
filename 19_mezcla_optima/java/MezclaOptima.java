// Ejemplo 19. Orden óptimo para mezclar ficheros ordenados de dos en dos.
import java.util.List;
import java.util.PriorityQueue;

public class MezclaOptima {
    public static void main(String[] args) {
        List<Integer> registros = List.of(35, 12, 50, 8, 20, 15);   // en miles

        // Mezcla secuencial: el resultado se combina con el fichero siguiente.
        int acumulado = registros.get(0);
        int secuencial = 0;
        for (int tam : registros.subList(1, registros.size())) {
            acumulado += tam;
            secuencial += acumulado;
        }
        System.out.println("Mezcla secuencial: " + secuencial + " mil registros movidos");

        // Mezcla voraz: siempre los dos ficheros más pequeños.
        PriorityQueue<Integer> cola = new PriorityQueue<>(registros);
        int coste = 0;
        while (cola.size() > 1) {
            int a = cola.poll();
            int b = cola.poll();
            coste += a + b;
            System.out.printf("  %d + %d = %d (acumulado %d)%n", a, b, a + b, coste);
            cola.add(a + b);
        }
        System.out.println("Mezcla voraz     : " + coste + " mil registros movidos");
    }
}
