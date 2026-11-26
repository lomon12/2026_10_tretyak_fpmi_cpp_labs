#pragma once

#include <cmath>

class Complex {
    private:
    double real_part;
    double imag_part;

    public:
    Complex();
    Complex(double real);
    Complex(double real, double imag);

    double Real() const;
    void Real(double value);

    double Imag() const;
    void Imag(double value);

    double Abs() const;

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    Complex operator+() const;
    Complex operator-() const;
};