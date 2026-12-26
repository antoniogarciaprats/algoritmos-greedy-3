"""Ejemplo 20. Conjuntos disjuntos: unión por tamaño y compresión de caminos."""


class Conjuntos:
    def __init__(self, n: int):
        self.padre = list(range(n))     # cada elemento es su propia raíz
        self.tam = [1] * n              # válido solo en las raíces
        self.componentes = n

    def buscar(self, x: int) -> int:
        """Localiza la raíz y después cuelga de ella todo el camino."""
        raiz = x
        while self.padre[raiz] != raiz:
            raiz = self.padre[raiz]
        while self.padre[x] != raiz:
            siguiente = self.padre[x]
            self.padre[x] = raiz
            x = siguiente
        return raiz

    def unir(self, a: int, b: int) -> bool:
        """Devuelve False si ambos ya estaban en el mismo conjunto."""
        a, b = self.buscar(a), self.buscar(b)
        if a == b:
            return False
        if self.tam[a] < self.tam[b]:
            a, b = b, a
        self.padre[b] = a               # el árbol pequeño cuelga del grande
        self.tam[a] += self.tam[b]
        self.componentes -= 1
        return True

    def __str__(self) -> str:
        return "padre: " + " ".join(map(str, self.padre))


def main() -> None:
    pares = [(0, 1), (2, 3), (1, 3), (4, 5), (6, 7), (5, 7), (0, 2), (3, 7)]
    c = Conjuntos(8)
    for a, b in pares:
        estado = "fusion" if c.unir(a, b) else "sin efecto"
        print(f"unir({a}, {b}): {estado}, componentes = {c.componentes}")
    print(c)
    print(f"buscar(7) = {c.buscar(7)}")
    print(c)


if __name__ == "__main__":
    main()
