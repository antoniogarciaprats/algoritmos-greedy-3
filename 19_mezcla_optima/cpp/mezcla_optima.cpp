// Ejemplo 19. Orden óptimo para mezclar ficheros ordenados de dos en dos.
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    const std::vector<int> registros{35, 12, 50, 8, 20, 15};     // en miles

    // Mezcla secuencial: el resultado se combina con el fichero siguiente.
    int acumulado = registros.front(), secuencial = 0;
    for (size_t i = 1; i < registros.size(); ++i) {
        acumulado += registros[i];
        secuencial += acumulado;
    }
    std::cout << "Mezcla secuencial: " << secuencial << " mil registros movidos\n";

    // Mezcla voraz: siempre los dos ficheros más pequeños.
    std::priority_queue<int, std::vector<int>, std::greater<int>> cola(
        registros.begin(), registros.end());
    int coste = 0;
    while (cola.size() > 1) {
        const int a = cola.top(); cola.pop();
        const int b = cola.top(); cola.pop();
        coste += a + b;
        std::cout << "  " << a << " + " << b << " = " << a + b
                  << " (acumulado " << coste << ")\n";
        cola.push(a + b);
    }
    std::cout << "Mezcla voraz     : " << coste << " mil registros movidos\n";
}
