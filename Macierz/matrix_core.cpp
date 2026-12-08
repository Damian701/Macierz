#include "matrix.h"
#include <cstdlib>
#include <ctime>
#include <stdexcept>


matrix::matrix(void) : data(nullptr), n(0), allocated_n(0) {}

matrix::matrix(int n) : data(nullptr), n(0), allocated_n(0) {
    alokuj(n);
}

matrix::matrix(int n, int* t) : data(nullptr), n(0), allocated_n(0) {
    alokuj(n);
    if (t != nullptr) {
        for (int i = 0; i < n * n; ++i) {
            data[i] = t[i];
        }
    }
}

matrix::matrix(const matrix& m) : data(nullptr), n(0), allocated_n(0) {
    if (m.n > 0) {
        alokuj(m.n);
        for (int i = 0; i < n * n; ++i) {
            data[i] = m.data[i];
        }
    }
}

matrix::~matrix(void) {
    // unique_ptr sam zwalnia pamiêæ
}

matrix& matrix::alokuj(int new_n) {
    if (new_n <= 0) return *this;

    if (!data || allocated_n < new_n) {
        data = std::make_unique<int[]>(new_n * new_n);
        allocated_n = new_n;
        for (int i = 0; i < new_n * new_n; ++i) {
            data[i] = 0;
        }
    }

    n = new_n;
    return *this;
}


matrix& matrix::wstaw(int x, int y, int wartosc) {
    if (x >= 0 && x < n && y >= 0 && y < n && data) {
        data[x * n + y] = wartosc;
    }
    return *this;
}

int matrix::pokaz(int x, int y) {
    if (x >= 0 && x < n && y >= 0 && y < n && data) {
        return data[x * n + y];
    }
    throw std::out_of_range("Indeks poza zakresem macierzy");
}

matrix& matrix::dowroc(void) {
    if (!data || n <= 1) return *this;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            std::swap(data[i * n + j], data[j * n + i]);
        }
    }
    return *this;
}

matrix& matrix::losuj(void) {
    if (!data) return *this;
    for (int i = 0; i < n * n; ++i) {
        data[i] = std::rand() % 10;
    }
    return *this;
}

matrix& matrix::losuj(int x) {
    if (!data || n == 0 || x <= 0) return *this;
    for (int i = 0; i < x; ++i) {
        int r = std::rand() % n;
        int c = std::rand() % n;
        data[r * n + c] = std::rand() % 10;
    }
    return *this;
}

