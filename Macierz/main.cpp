#include "matrix.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include "matrix.h"

// Pomocnicza funkcja generująca i wczytująca plik z danymi dla n=30
void zapiszPrzykladowyPlik(const std::string& nazwa, int n) {
    std::ofstream plik(nazwa);
    plik << n << "\n";
    for (int i = 0; i < n * n; ++i) {
        plik << (i % 9 + 1) << " ";
    }
    plik.close();
}

matrix wczytajZPliku(const std::string& nazwa) {
    std::ifstream plik(nazwa);
    int n = 0;
    plik >> n;
    auto buf = std::make_unique<int[]>(n * n);
    for (int i = 0; i < n * n; ++i) {
        plik >> buf[i];
    }
    return matrix(n, buf.get());
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 1. Testy Etapu 1 (podstawy i wzorce)
    matrix A(3);
    int t3[3] = {1, 2, 3};
    A.diagonalna(t3);
    std::cout << "Macierz A (diagonalna):\n" << A << "\n";

    A.wstaw(0, 2, 7);
    A.dowroc();
    std::cout << "A po wstaw(0,2,7) i dowroc:\n" << A << "\n";

    matrix B(3);
    B.przekatna();
    std::cout << "B (przekatna):\n" << B << "\n";

    // 2. Testy operatorów arytmetycznych
    A + B;
    std::cout << "A + B:\n" << A << "\n";

    A * B;
    std::cout << "A * B:\n" << A << "\n";

    A + 2;
    A - 1;
    A * 2;
    std::cout << "A po operacjach z int:\n" << A << "\n";

    matrix C = 10 + B;
    matrix D = 2 * B;
    matrix E = 5 - B;
    std::cout << "C = 10 + B:\n" << C << "\n";

    // 3. Testy ++, --, +=, -=, *=, ()
    C++;
    C--;
    C += 3;
    C -= 1;
    C *= 2;
    C(4.99); // doda 4 (część całkowita)
    std::cout << "C po ++, --, +=, -=, *=, (4.99):\n" << C << "\n";

    // 4. Testy porównań
    std::cout << "Czy C > B? " << (C > B ? "TAK" : "NIE") << "\n";
    std::cout << "Czy B < C? " << (B < C ? "TAK" : "NIE") << "\n";
    std::cout << "Czy C == C? " << (C == C ? "TAK" : "NIE") << "\n\n";

    // 5. Test zabezpieczenia przed mnożeniem niezgodnych wymiarów
    try {
        matrix M2(2);
        matrix M4(4);
        M2 * M4;
    } catch (const std::invalid_argument& e) {
        std::cout << "Zlapano wyjatek (poprawne zabezpieczenie): " << e.what() << "\n\n";
    }

    // 6. Test wczytywania z pliku dla n = 30
    zapiszPrzykladowyPlik("dane30.txt", 30);
    matrix Duza = wczytajZPliku("dane30.txt");
    Duza += 1;
    std::cout << "Duza macierz 30x30 wczytana z pliku. Element [29][29] po +=1: "
              << Duza.pokaz(29, 29) << "\n";

    return 0;
}