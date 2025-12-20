#include <iostream>
using namespace std;

class Complex
{
    double a, b; // Real part (a), Imaginary part (b)
public:
    // Constructors
    Complex() : a(0), b(0) {}
    Complex(double a1, double b1) : a(a1), b(b1) {}

    // Overloading + (Addition)
    Complex operator+(const Complex &second)
    {
        Complex temp;
        temp.a = a + second.a;
        temp.b = b + second.b;
        return temp;
    }

    // Overloading - (Subtraction)
    Complex operator-(const Complex &second)
    {
        Complex temp;
        temp.a = a - second.a;
        temp.b = b - second.b;
        return temp;
    }

    // Overloading * (Multiplication)
    // Formula: (a + ib)(c + id) = (ac - bd) + i(ad + bc)
    Complex operator*(const Complex &second)
    {
        Complex temp;
        temp.a = (a * second.a) - (b * second.b);
        temp.b = (a * second.b) + (b * second.a);
        return temp;
    }

    // Overloading / (Division)
    // The fraction is multiplied by (c - id)/(c - id).
    Complex operator/(const Complex &second)
    {
        Complex temp;
        int denominator = (second.a * second.a) + (second.b * second.b);
        if (denominator == 0) {
            cout << "Error: Division by zero" << endl;
            return temp; // Return 0,0
        }

        temp.a = ((a * second.a) + (b * second.b)) / denominator;
        temp.b = ((b * second.a) - (a * second.b)) / denominator;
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
    Complex c(1, 2);   // 1 + 2i
    Complex d(30, 2);   // 30 + 2i
    cout << "A: ";
    a.display();
    cout << "B: ";
    b.display();
    cout << "C: ";
    c.display();
    cout << "D: ";
    d.display();
    cout << "\n--- Testing Operators ---\n";

    Complex final = a - b * c + d;
    cout << "Result of a-b*c+d: ";
    final.display();

    return 0;
}
/*
A: 10 + 5i
B: 2 + 3i
C: 1 + 2i
D: 30 + 2i

--- Testing Operators ---
Result of a-b*c+d: 44 + 0i
*/
