#include "oop_complex.h"
#include <cmath>
#include <iostream>

Complex::Complex():
real_part(0), imag_part(0){}

Complex::Complex(double real):         
real_part(real), imag_part(0){}

Complex::Complex(double real, double imag):         
real_part(real), imag_part(imag){}

double Complex::Real() const{
    return real_part;
}

double Complex::Imag() const{
    return imag_part;
}

void Complex::Real(double value){
    real_part = value;
}

void Complex::Imag(double value){
    imag_part = value;
}

double Complex::Abs() const {
    return std::sqrt(real_part*real_part + imag_part*imag_part);
}

bool Complex::operator==(const Complex& other) const {
    return real_part == other.real_part && imag_part == other.imag_part;
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return Complex(real_part, imag_part);
}

Complex Complex::operator-() const {
    return Complex(-real_part, -imag_part);
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(real_part + other.real_part, imag_part + other.imag_part);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(real_part - other.real_part, imag_part - other.imag_part);
}

Complex Complex::operator*(const Complex& other) const {
    return Complex(real_part * other.real_part - imag_part * other.imag_part
                ,real_part * other.imag_part + imag_part * other.real_part);
}

Complex Complex::operator/(const Complex& other) const {
    double denominator = other.real_part * other.real_part + other.imag_part * other.imag_part;
    return Complex(
        (real_part * other.real_part + imag_part * other.imag_part) / denominator,
        (imag_part * other.real_part - real_part * other.imag_part) / denominator
    );
}

Complex& Complex::operator+=(const Complex& other){
    *this = *this + other;
    return *this;
}

Complex& Complex::operator-=(const Complex& other){
    *this = *this - other;
    return *this;
}

Complex& Complex::operator*=(const Complex& other){
    *this = *this * other;
    return *this;
}

Complex& Complex::operator/=(const Complex& other){
    *this = *this / other;
    return *this;
}