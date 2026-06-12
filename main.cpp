#include <iostream>
using namespace std;

class Fraction {
private:
    int num;
    int den;


    int gcd(int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    void reduce() {
        int g = gcd(num, den);
        num /= g;
        den /= g;
    }

public:
    Fraction() {
        num = 0;
        den = 1;
    }

    Fraction(int n, int d) {
        num = n;
        den = (d == 0) ? 1 : d;
        reduce();
    }

    Fraction operator+(const Fraction& other) {
        int newNum = num * other.den + other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    Fraction operator-(const Fraction& other) {
        int newNum = num * other.den - other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    bool operator==(const Fraction& other) {
        return (num * other.den == other.num * den);
    }

    bool operator>(const Fraction& other) {
        return (num * other.den > other.num * den);
    }

    friend ostream& operator<<(ostream& out, const Fraction& f);
    friend istream& operator>>(istream& in, Fraction& f);
};


ostream& operator<<(ostream& out, const Fraction& f) {
    if (f.den == 1)
        out << f.num;
    else
        out << f.num << "/" << f.den;
    return out;
}


istream& operator>>(istream& in, Fraction& f) {
    char slash;
    in >> f.num >> slash >> f.den;
    if (f.den == 0) f.den = 1;

    if (f.den < 0) {
        f.num = -f.num;
        f.den = -f.den;
    }
    return in;
}

int main() {
    Fraction a, b;

    cout << "enter the first fraction(example: 1/2): ";
    cin >> a;
    cout << "enter the second fraction: ";
    cin >> b;


    cout << "\nArithmetic" << endl;
    cout << a << " + " << b << " = " << a + b << endl;
    cout << a << " - " << b << " = " << a - b << endl;

    cout << "\nComparison" << endl;
    cout << a << " == " << b << " : " << (a == b ? "Yes" : "No") << endl;
    cout << a << " > " << b << "  : " << (a > b ? "Yes" : "No") << endl;

    cout << "\nConstructors" << endl;
    Fraction defaultFrac;
    Fraction paramFrac(5, 10);
    cout << "Default constructor: " << defaultFrac << endl;
    cout << "Constructor with parameters: " << paramFrac << endl;

    return 0;
}