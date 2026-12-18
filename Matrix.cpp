#include <bits/stdc++.h>

using namespace std;

template <typename T> struct Matrix {
    vector<vector<T>> mat;
    int n, m;
    Matrix(int _n, int _m) : n(_n), m(_m) { mat.resize(n, vector<T>(m, 0)); }
    Matrix(const vector<vector<T>> &a) : n((int)a.size()), m((int)a[0].size()) {
        mat = a;
    }
    Matrix operator*(const Matrix &b) const {
        assert(m == b.n);
        Matrix res(n, b.m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < b.m; j++) {
                for (int k = 0; k < m; k++) {
                    res.mat[i][j] += mat[i][k] * b.mat[k][j];
                }
            }
        }
        return res;
    }
    Matrix operator+(const Matrix &b) const {
        assert(n == b.n && m == b.m);
        Matrix res(n, m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                res.mat[i][j] = mat[i][j] + b.mat[i][j];
            }
        }
        return res;
    }

    Matrix operator+=(const Matrix &b) {
        assert(n == b.n && m == b.m);
        *this = (*this) + b;
        return *this;
    }

    Matrix operator*=(const Matrix &b) {
        assert(m == b.n);
        *this = (*this) * b;
        return *this;
    }

    Matrix pow(int p) const {
        assert(n == m);
        Matrix res(n, n);
        for (int i = 0; i < n; i++)
            res.mat[i][i] = 1;
        Matrix base = *this;
        while (p) {
            if (p & 1)
                res = res * base;
            base = base * base;
            p >>= 1;
        }
        return res;
    }
};

int main() { return 0; }
