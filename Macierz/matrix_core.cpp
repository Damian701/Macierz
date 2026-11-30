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

matrix::matrix(matrix& m) : data(nullptr), n(0), allocated_n(0) {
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


