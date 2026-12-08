#include "matrix.h"
#include "matrix.h"

matrix& matrix::operator++(int) {
    for (int i = 0; i < n * n; ++i) {
        data[i] += 1;
    }
    return *this;
}

matrix& matrix::operator--(int) {
    for (int i = 0; i < n * n; ++i) {
        data[i] -= 1;
    }
    return *this;
}

matrix& matrix::operator+=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] += a;
    }
    return *this;
}

matrix& matrix::operator-=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] -= a;
    }
    return *this;
}

matrix& matrix::operator*=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] *= a;
    }
    return *this;
}

matrix& matrix::operator=(int a) {
    for (int i = 0; i < n * n; ++i) {
        data[i] = a;
    }
    return *this;
}

matrix& matrix::operator()(double a) {
    int calkowita = static_cast<int>(a);
    for (int i = 0; i < n * n; ++i) {
        data[i] += calkowita;
    }
    return *this;
}
bool matrix::operator==(const matrix& m) {
    if (n != m.n) return false;
    for (int i = 0; i < n * n; ++i) {
        if (data[i] != m.data[i]) return false;
    }
    return true;
}

bool matrix::operator>(const matrix& m) {
    if (n != m.n) return false;
    for (int i = 0; i < n * n; ++i) {
        if (!(data[i] > m.data[i])) return false;
    }
    return true;
}

bool matrix::operator<(const matrix& m) {
    if (n != m.n) return false;
    for (int i = 0; i < n * n; ++i) {
        if (!(data[i] < m.data[i])) return false;
    }
    return true;
}