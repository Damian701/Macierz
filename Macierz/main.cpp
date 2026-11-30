#include "matrix.h"
#include <iostream>
#include <ctime>

void wypisz(matrix& m) {
    int n = m.rozmiar();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << m.pokaz(i, j) << " ";
        }
        std::cout << "\n";
    }
    std::cout << "---\n";
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Test małej macierzy (n=4)
    matrix m(4);
    m.szachownica();
    std::cout << "Szachownica 4x4:\n";
    wypisz(m);

    int tab[4] = {1, 2, 3, 4};
    m.diagonalna_k(1, tab);
    std::cout << "Diagonalna k=1:\n";
    wypisz(m);

    m.dowroc();
    std::cout << "Po dowroc (transpozycja):\n";
    wypisz(m);

    // Test wymagań dla n >= 30
    matrix duza(30);
    duza.losuj();
    std::cout << "Duza macierz 30x30 element [29][29]: " << duza.pokaz(29, 29) << "\n";

    return 0;
}