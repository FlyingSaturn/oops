#include <iostream>
using namespace std;

class Complex
{
    double a, b; // Real part (a), Imaginary part (b)
public:
    // Constructors
    Complex() : a(0), b(0) {}
    Complex(double a1, double b1) : a(a1), b(b1) {}


    // Overloading * (Multiplication)
    // Formula: (a + ib)(c + id) = (ac - bd) + i(ad + bc)
    Complex operator*(const Complex &second)
    {
        Complex temp;
        temp.a = (a * second.a) - (b * second.b);
        temp.b = (a * second.b) + (b * second.a);
        return temp;
    }

    // Helper to display clearly: a + ib
    void display() {
        cout << a << " + " << b << "i" << endl;
    }
};

int main() {
    Complex a(10, 5);  // 10 + 5i
    Complex b(2, 3);   // 2 + 3i
    cout << "A: ";
    a.display();
    cout << "B: ";
    b.display();
    Complex final = a * b;
    cout << "Result of a*b: ";
    final.display();

    return 0;
}
/*
A: 10 + 5i
B: 2 + 3i
*/
