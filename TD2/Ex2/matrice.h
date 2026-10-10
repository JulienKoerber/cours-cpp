#ifndef MATRICE_H
#define MATRICE_H
#include <iostream>
#include <vector>

using namespace std;

class MatrixBase { // Classe MatrixBase
protected:
    vector<vector<double>> data;
    size_t rows;
    size_t cols;

public:
    // Constructeurs
    MatrixBase();
    MatrixBase(size_t r, size_t c);
    virtual ~MatrixBase();

    size_t GetRows() const;
    size_t GetCols() const;

    double getElement(size_t r, size_t c) const;


    virtual void Display(ostream& os) const;
};

class MatrixNumerical : public MatrixBase{
public:
    friend MatrixNumerical getCoFactor(const MatrixNumerical& mat, int p, int q, int n);

    MatrixNumerical();
    MatrixNumerical(size_t r, size_t c);
    MatrixNumerical(size_t r, size_t c, double initialVal);
    MatrixNumerical(const MatrixBase& base);
    double getDeterminant() const; // fonction getDeterminant

    MatrixNumerical operator+(const MatrixNumerical& other) const; // Surcharge opérateurs
    MatrixNumerical operator-(const MatrixNumerical& other) const;
    MatrixNumerical operator*(const MatrixNumerical& other) const;

    MatrixNumerical getInverse() const; // Fonction getInverse

    MatrixNumerical operator/(const MatrixNumerical& other) const; // Surcharge de l'opérateur
 
    static MatrixNumerical getIdentity(int size); // fonciton getIdentify
};
// fonction externe cofacteurs
MatrixNumerical getCoFactor(const MatrixNumerical& mat, int p, int q, int n);

#endif