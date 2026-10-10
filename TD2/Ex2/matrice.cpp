#include "matrice.h"
#include <iomanip>
#include <cmath>
#include <stdexcept>

MatrixBase::MatrixBase() : rows(0), cols(0) {} // Constructeur par défaut

MatrixBase::MatrixBase(size_t r, size_t c) : rows(r), cols(c) { // avec dimensions
    // Initialise chaque élément à zéro.
    data.resize(rows, vector<double>(cols, 0.0));
}

MatrixBase::~MatrixBase() {}

size_t MatrixBase::GetRows() const { return rows; }
size_t MatrixBase::GetCols() const { return cols; }

void MatrixBase::Display(ostream& os) const {
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            os << setw(8) << data[i][j] << " ";
        }
        os << endl;
    }
}

MatrixNumerical::MatrixNumerical() : MatrixBase() {}

MatrixNumerical::MatrixNumerical(size_t r, size_t c) : MatrixBase(r, c) {}

MatrixNumerical::MatrixNumerical(size_t r, size_t c, double val) : MatrixBase(r, c) {
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            data[i][j] = val;
}

MatrixNumerical::MatrixNumerical(const MatrixBase& base) : MatrixBase(base.GetRows(), base.GetCols()) {
    // Conserve les dimensions de la matrice de base et initialise ses éléments à zéro.
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            data[i][j] = 0.0;
}

// les opérateurs simples
MatrixNumerical MatrixNumerical::operator+(const MatrixNumerical& o) const {
    MatrixNumerical res(rows, cols);
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            res.data[i][j] = data[i][j] + o.data[i][j];
    return res;
}

MatrixNumerical MatrixNumerical::operator-(const MatrixNumerical& o) const {
    MatrixNumerical res(rows, cols);
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            res.data[i][j] = data[i][j] - o.data[i][j];
    return res;
}

MatrixNumerical MatrixNumerical::operator*(const MatrixNumerical& o) const {
    MatrixNumerical res(rows, o.cols, 0.0);
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < o.cols; ++j)
            // Chaque élément est le produit scalaire d'une ligne et d'une colonne.
            for (size_t k = 0; k < cols; ++k)
                res.data[i][j] += data[i][k] * o.data[k][j];
    return res;
}

// Construit la sous-matrice en retirant la ligne p et la colonne q.
MatrixNumerical getCoFactor(const MatrixNumerical& mat, int p, int q, int n) {
    MatrixNumerical temp(n - 1, n - 1);
    int r = 0, c = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != p && j != q) {
                temp.data[r][c++] = mat.data[i][j];
                if (c == n - 1) { c = 0; r++; }
            }
        }
    }
    return temp;
}

double MatrixNumerical::getDeterminant() const {
    int n = static_cast<int>(rows);
    if (n == 1) return data[0][0];
    if (n == 2) return data[0][0] * data[1][1] - data[0][1] * data[1][0];

    double det = 0;
    int sign = 1;
    // Développe le déterminant selon la première ligne.
    for (int f = 0; f < n; f++) {
        MatrixNumerical sub = getCoFactor(*this, 0, f, n);
        det += sign * data[0][f] * sub.getDeterminant();
        sign = -sign;
    }
    return det;
}

MatrixNumerical MatrixNumerical::getInverse() const {
    double det = getDeterminant();
    int n = static_cast<int>(rows);
    MatrixNumerical inv(n, n);
    
    if (n == 1) {
        inv.data[0][0] = 1.0 / data[0][0];
        return inv;
    }

    MatrixNumerical adj(n, n);
    // Calcule les cofacteurs et les transpose pour former la comatrice adjointe.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            MatrixNumerical sub = getCoFactor(*this, i, j, n);
            int sign = ((i + j) % 2 == 0) ? 1 : -1;
            adj.data[j][i] = sign * sub.getDeterminant(); // Transposée de la comatrice
        }
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inv.data[i][j] = adj.data[i][j] / det;

    return inv;
}

MatrixNumerical MatrixNumerical::operator/(const MatrixNumerical& o) const {
    return (*this) * o.getInverse();
}

MatrixNumerical MatrixNumerical::getIdentity(int size) {
    MatrixNumerical id(size, size, 0.0);
    for (int i = 0; i < size; ++i) id.data[i][i] = 1.0;
    return id;
}
