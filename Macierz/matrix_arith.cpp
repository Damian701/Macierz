#include "matrix.h"
#include "matrix.h"
#include <stdexcept>

matrix& matrix::operator+(matrix& m) {
    if (n != m.n) {
        throw std::invalid_argument("Nie mozna dodawac macierzy o roznych wymiarach!");
    }
    for (int i = 0; i < n * n; ++i) {
        data[i] += m.data[i];
    }
    return *this;
}

matrix& matrix::operator*(matrix& m) {
    if (n != m.n) {
        throw std::invalid_argument("Nie mozna mnozyc macierzy o niezgodnych wymiarach!");
    }
    auto wynik = std::make_unique<int[]>(n * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int suma = 0;
            for (int k = 0; k < n; ++k) {
                suma += data[i * n + k] * m.data[k * n + j];
            }
            wynik[i * n + j] = suma;
        }
    }
    for (int i = 0; i < n * n; ++i) {
        data[i] = wynik[i];
    }
    return *this;
}

std::ostream& operator<<(std::ostream& o, matrix& m) {
    for (int i = 0; i < m.n; ++i) {
        for (int j = 0; j < m.n; ++j) {
            o << m.data[i * m.n + j] << "\t";
        }
        o << "\n";
    }
    return o;
}

matrix& matrix::operator+(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] += a;
    }
    return *this;
}

matrix& matrix::operator*(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] *= a;
    }
    return *this;
}

matrix& matrix::operator-(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] -= a;
    }
    return *this;
}

matrix operator+(int a, matrix& m) {
    matrix wynik(m);
    for (int i = 0; i < wynik.n * wynik.n; ++i) {
        wynik.data[i] = a + m.data[i];
    }
    return wynik;
}

matrix operator*(int a, matrix& m) {
    matrix wynik(m);
    for (int i = 0; i < wynik.n * wynik.n; ++i) {
        wynik.data[i] = a * m.data[i];
    }
    return wynik;
}

matrix operator-(int a, matrix& m) {
    matrix wynik(m);
    for (int i = 0; i < wynik.n * wynik.n; ++i) {
        wynik.data[i] = a - m.data[i];
    }
    return wynik;
}