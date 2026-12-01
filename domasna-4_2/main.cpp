#include <iostream>
#include <cmath>
using namespace std;

class CPX {
public:
    float re, im;

    CPX(float re = .0f, float im = .0f): re(re), im(im) {}

    ~CPX() {}

    CPX(const CPX &orig): re(orig.re), im(orig.im) {}

    CPX operator+(CPX r) {
        CPX rez(*this);
        rez.re += r.re;
        rez.im += r.im;
        return rez;
    }

    CPX operator*(CPX r) {
        CPX rez;
        rez.re = this->re * r.re - this->im * r.im;
        rez.im = this->re * r.im + this->im * r.re;
        return rez;
    }

    CPX operator/(CPX r) {
        CPX rez;
        float imenitel = r.re * r.re + r.im * r.im;

        rez.re = (this->re * r.re + this->im * r.im) / imenitel;
        rez.im = (this->im * r.re - this->re * r.im) / imenitel;

        return rez;
    }

    float operator~() {
        return sqrt(this->re * this->re + this->im * this->im);
    }
//---------------------------------------------------------------------------------------------
    
    CPX& operator+=(CPX r) {
        re += r.re;
        im += r.im;
        return *this;
    }

    
    CPX& operator-=(CPX r) {
        re -= r.re;
        im -= r.im;
        return *this;
    }

    
    CPX& operator*=(CPX r) {
        float temp = re * r.re - im * r.im;
        im = re * r.im + im * r.re;
        re = temp;
        return *this;
    }


    CPX& operator/=(CPX r) {
        float imenitel = r.re * r.re + r.im * r.im;

        float temp = (re * r.re + im * r.im) / imenitel;
        im = (im * r.re - re * r.im) / imenitel;
        re = temp;
        return *this;
    }

    
    bool operator==(CPX r) {
        return re == r.re && im == r.im;
    }

    
    bool operator!=(CPX r) {
        return re != r.re || im != r.im;
    }

    // Prefix ++
    CPX& operator++() {
        re++;
        return *this;
    }

    // Postfix ++
    CPX operator++(int) {
        CPX temp(*this);
        re++;
        return temp;
    }

    // Prefix --
    CPX& operator--() {
        re--;
        return *this;
    }

    // Postfix --
    CPX operator--(int) {
        CPX temp(*this);
        re--;
        return temp;
    }

    void print() {
        cout << this->re
             << ((this->im >= 0) ? "+" : "")
             << this->im << "i\n";
    }
};

int main() {
    float a, b, c, d;

    cout << "prviot kompleksen broj (re im): ";
    cin >> a >> b;

    cout << "vtoriot kompleksen broj (re im): ";
    cin >> c >> d;

    CPX z1(a, b);
    CPX z2(c, d);

    cout << endl;

    cout << "Zbir: ";
    (z1 + z2).print();

    cout << "Proizvod: ";
    (z1 * z2).print();

    if (c != 0 || d != 0) {
        cout << "Kolicnik: ";
        (z1 / z2).print();
    } else {
        cout << "Delenje so nula ne e dozvoleno\n";
    }

    cout << "Modul na prviot broj: " << ~z1 << endl;
    cout << "Modul na vtoriot broj: " << ~z2 << endl;


    // Operatorite +=, -=, *=, /=

    CPX z3(z1);

    cout << "\nOperatori za dodeluvanje:\n";

    cout << "Pocetna vrednost na z3: ";
    z3.print();

    z3 += z2;
    cout << "z3 += z2: ";
    z3.print();

    z3 -= z2;
    cout << "z3 -= z2: ";
    z3.print();

    z3 *= z2;
    cout << "z3 *= z2: ";
    z3.print();

    if (c != 0 || d != 0) {
        z3 /= z2;
        cout << "z3 /= z2: ";
        z3.print();
    }


    // Operatorite == i !=

    cout << "\nOperatori za sporedba:\n";

    cout << "z1 == z2: " << (z1 == z2) << endl;
    cout << "z1 != z2: " << (z1 != z2) << endl;


    // Operatorite ++ i --

    CPX z4(z1);

    cout << "\nPrefix i postfix operatori:\n";

    cout << "Pocetna vrednost na z4: ";
    z4.print();

    cout << "++z4: ";
    (++z4).print();

    cout << "z4++: ";
    (z4++).print();

    cout << "z4 po postfix ++: ";
    z4.print();

    cout << "--z4: ";
    (--z4).print();

    cout << "z4--: ";
    (z4--).print();

    cout << "z4 po postfix --: ";
    z4.print();

    return 0;
}