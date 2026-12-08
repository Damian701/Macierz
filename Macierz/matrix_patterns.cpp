#include "matrix.h"
#include "matrix.h"


matrix& matrix::diagonalna(int* t) {
    if (!data || !t) return *this;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            data[i * n + j] = (i == j) ? t[i] : 0;
        }
    }
    return *this;
}

matrix& matrix::diagonalna_k(int k, int* t) {
    if (!data || !t) return *this;
    for (int i = 0; i < n * n; ++i) {
        data[i] = 0;
    }

    int idx = 0;
    for (int i = 0; i < n; ++i) {
        int j = i + k; // k > 0 przesuwa w górę (w prawo), k < 0 w dół (w lewo)
        if (j >= 0 && j < n) {
            data[i * n + j] = t[idx++];
        }
    }
    return *this;
}

matrix& matrix::przekatna(void) {
    if (!data) return *this;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            data[i * n + j] = (i == j) ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::pod_przekatna(void) {
    if (!data) return *this;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            data[i * n + j] = (i > j) ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::nad_przekatna(void) {
    if (!data) return *this;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            data[i * n + j] = (i < j) ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::kolumna(int x, int* t) {
    if (!data || !t || x < 0 || x >= n) return *this;
    for (int i = 0; i < n; ++i) {
        data[i * n + x] = t[i];
    }
    return *this;
}

matrix& matrix::wiersz(int y, int* t) {
    if (!data || !t || y < 0 || y >= n) return *this;
    for (int j = 0; j < n; ++j) {
        data[y * n + j] = t[j];
    }
    return *this;
}

matrix& matrix::szachownica(void) {
    if (!data) return *this;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            data[i * n + j] = ((i + j) % 2 == 0) ? 0 : 1;
        }
    }
    return *this;
}