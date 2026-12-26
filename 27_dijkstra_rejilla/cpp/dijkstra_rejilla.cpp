// Ejemplo 27. Ruta de menor coste en un mapa de casillas (S = salida,
// E = destino, # = muro, cifra = coste de entrar en la casilla).
#include <array>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <utility>
#include <vector>

int coste(char casilla) {
    switch (casilla) {
    case 'S': return 0;
    case 'E': return 1;
    default:  return casilla - '0';
    }
}

int main() {
    std::vector<std::string> mapa{"S1291111", "1#2#1#91", "11115#21",
                                  "9#9#1#11", "2111112#", "1#911#1E"};
    const int filas = static_cast<int>(mapa.size());
    const int cols = static_cast<int>(mapa[0].size());
    constexpr std::array<std::pair<int, int>, 4> MOVIMIENTOS{
        {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};                    // N, E, S, O
    constexpr int INF = std::numeric_limits<int>::max();

    // Cada casilla se identifica con un único entero: fila * cols + columna.
    int salida = 0, destino = 0;
    for (int k = 0; k < filas * cols; ++k) {
        if (mapa[k / cols][k % cols] == 'S') salida = k;
        if (mapa[k / cols][k % cols] == 'E') destino = k;
    }
    std::vector<int> dist(filas * cols, INF), previo(filas * cols, -1);
    using Entrada = std::pair<int, int>;                        // (distancia, casilla)
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<>> cola;
    dist[salida] = 0;
    cola.emplace(0, salida);
    while (!cola.empty()) {
        const auto [d, actual] = cola.top();
        cola.pop();
        if (actual == destino) break;                           // distancia definitiva
        if (d > dist[actual]) continue;                         // entrada obsoleta
        for (const auto& [df, dc] : MOVIMIENTOS) {
            const int f = actual / cols + df, c = actual % cols + dc;
            if (f < 0 || f >= filas || c < 0 || c >= cols || mapa[f][c] == '#') continue;
            const int k = f * cols + c, nueva = d + coste(mapa[f][c]);
            if (nueva < dist[k]) {
                dist[k] = nueva;
                previo[k] = actual;
                cola.emplace(nueva, k);
            }
        }
    }
    if (dist[destino] == INF) {
        std::cout << "No hay ruta\n";
        return 1;
    }
    int pasos = 0;
    for (int k = destino; k != salida; k = previo[k], ++pasos)
        if (k != destino) mapa[k / cols][k % cols] = '*';
    for (const auto& fila : mapa) std::cout << fila << '\n';
    std::cout << "Coste minimo: " << dist[destino] << " en " << pasos << " pasos\n";
}
