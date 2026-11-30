#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <memory>

class matrix {
private:
    std::unique_ptr<int[]> data;
    int n;            // aktualny wymiar macierzy (n x n)
    int allocated_n;  // faktycznie zaalokowany wymiar (dla metody alokuj)

public:
    matrix(void);
    matrix(int n);
    matrix(int n, int* t);
    matrix(matrix& m);
    ~matrix(void);

    matrix& alokuj(int n);
    matrix& wstaw(int x, int y, int wartosc);
    int pokaz(int x, int y);
    matrix& dowroc(void);
    matrix& losuj(void);
    matrix& losuj(int x);

    matrix& diagonalna(int* t);
    matrix& diagonalna_k(int k, int* t);
    matrix& kolumna(int x, int* t);
    matrix& wiersz(int y, int* t);
    matrix& przekatna(void);
    matrix& pod_przekatna(void);
    matrix& nad_przekatna(void);
    matrix& szachownica(void);

    int rozmiar() const { return n; }
};

#endif
