"""Ejemplo 26. Dijkstra con montículo indexado y operación disminuir clave."""
from math import inf


class MonticuloIndexado:
    def __init__(self, clave: list):
        self.clave = clave              # las distancias del algoritmo
        self.dato = []                  # vértices ordenados como montículo
        self.pos = [-1] * len(clave)    # pos[v]: índice de v; -1 si no está

    def __len__(self) -> int:
        return len(self.dato)

    def __contains__(self, v: int) -> bool:
        return self.pos[v] != -1

    def _menor(self, a: int, b: int) -> bool:
        return (self.clave[a], a) < (self.clave[b], b)

    def _intercambiar(self, i: int, j: int) -> None:
        d = self.dato
        d[i], d[j] = d[j], d[i]
        self.pos[d[i]] = i
        self.pos[d[j]] = j

    def _subir(self, i: int) -> None:
        while i > 0 and self._menor(self.dato[i], self.dato[(i - 1) // 2]):
            self._intercambiar(i, (i - 1) // 2)
            i = (i - 1) // 2

    def _bajar(self, i: int) -> None:
        d = self.dato
        while (h := 2 * i + 1) < len(d):
            if h + 1 < len(d) and self._menor(d[h + 1], d[h]):
                h += 1
            if not self._menor(d[h], d[i]):
                return
            self._intercambiar(i, h)
            i = h

    def insertar(self, v: int) -> None:
        self.pos[v] = len(self.dato)
        self.dato.append(v)
        self._subir(self.pos[v])

    def clave_disminuida(self, v: int) -> None:
        self._subir(self.pos[v])

    def extraer(self) -> int:
        self._intercambiar(0, len(self.dato) - 1)
        v = self.dato.pop()
        self.pos[v] = -1
        if self.dato:
            self._bajar(0)
        return v


def grafo_grande(n: int, extra: int, semilla: int):
    """Grafo dirigido: una cadena que lo conecta y arcos al azar."""
    def aleatorio(limite: int) -> int:
        nonlocal semilla
        semilla = (semilla * 1103515245 + 12345) % 2147483648
        return semilla // 65536 % limite

    grafo = [[] for _ in range(n)]
    for v in range(1, n):
        grafo[v - 1].append((v, aleatorio(100) + 1))
    for _ in range(extra):
        u, v = aleatorio(n), aleatorio(n)
        grafo[u].append((v, aleatorio(100) + 1))
    return grafo


def main() -> None:
    grafo = grafo_grande(2000, 10000, semilla=7)
    dist = [inf] * len(grafo)
    m = MonticuloIndexado(dist)
    maximo, inserciones, disminuciones = 0, 1, 0
    dist[0] = 0
    m.insertar(0)
    while m:
        maximo = max(maximo, len(m))
        u = m.extraer()                 # nunca hay entradas obsoletas
        for v, peso in grafo[u]:
            if dist[u] + peso >= dist[v]:
                continue
            dist[v] = dist[u] + peso
            if v in m:
                m.clave_disminuida(v)
                disminuciones += 1
            else:
                m.insertar(v)
                inserciones += 1
    print(f"Grafo de {len(grafo)} vertices y {sum(map(len, grafo))} arcos")
    print(f"  Suma de distancias: {sum(dist)}")
    print(f"  Tamano maximo del monticulo: {maximo}")
    print(f"  Inserciones: {inserciones}")
    print(f"  Disminuciones de clave: {disminuciones}")


if __name__ == "__main__":
    main()
