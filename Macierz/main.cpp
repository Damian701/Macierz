/**
 * @file main.cpp
 * @brief Plik główny uruchamiający testy funkcjonalności klasy matrix.
 *
 * Zawiera funkcje pomocnicze do zapisu i odczytu danych testowych z pliku
 * oraz funkcję main() weryfikującą działanie metod, operatorów i zabezpieczeń
 * klasy matrix (w tym dla macierzy o wymiarach n >= 30).
 */

#include "matrix.h"
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <stdexcept>

 /**
  * @brief Generuje i zapisuje do pliku tekstowego przykładowe dane dla macierzy kwadratowej.
  *
  * W pierwszej linii pliku zapisywany jest wymiar macierzy @p n, a następnie
  * @p n * @p n liczb całkowitych z zakresu od 1 do 9 oddzielonych spacjami.
  *
  * @param nazwa Nazwa (lub ścieżka) pliku wyjściowego.
  * @param n Wymiar generowanej macierzy kwadratowej (n x n).
  */
void zapiszPrzykladowyPlik(const std::string& nazwa, int n) {
    std::ofstream plik(nazwa);
    plik << n << "\n";
    for (int i = 0; i < n * n; ++i) {
        plik << (i % 9 + 1) << " ";
    }
    plik.close();
}

/**
 * @brief Wczytuje macierz kwadratową z pliku tekstowego.
 *
 * Odczytuje wymiar macierzy z początku pliku, alokuje tymczasowy bufor
 * przy użyciu std::unique_ptr, wczytuje elementy i tworzy obiekt klasy matrix.
 *
 * @param nazwa Nazwa (lub ścieżka) pliku wejściowego.
 * @return Obiekt klasy matrix utworzony na podstawie danych z pliku.
 */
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

/**
 * @brief Funkcja główna programu testująca klasę matrix.
 *
 * Kolejno testuje:
 * 1. Podstawowe metody i wzorce (diagonalna, wstaw, dowroc, przekatna).
 * 2. Operatory arytmetyczne macierzowe oraz z typem int.
 * 3. Operatory inkrementacji, dekrementacji, przypisania złożonego oraz operator().
 * 4. Operatory porównania (>, <, ==).
 * 5. Obsługę wyjątku przy próbie mnożenia macierzy o niezgodnych wymiarach.
 * 6. Wczytywanie i modyfikację dużej macierzy (n = 30) z pliku.
 *
 * @return Kod zakończenia programu (0 oznacza poprawne wykonanie).
 */
int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 1. Testy Etapu 1 (podstawy i wzorce)
    matrix A(3);
    int t3[3] = { 1, 2, 3 };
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

    A* B;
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
        M2* M4;
    }
    catch (const std::invalid_argument& e) {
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