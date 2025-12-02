#include <iostream>
#include <string>
using namespace std;

template<class T>
void swaps(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

int main()
{
    cout << "Before Swapping\tAfter swapping\n";
    string a = "Ram", b = "Shyam";
    cout << a << "\t" << b << "\t\t";
    swaps(a, b);
    cout << a << "\t" << b << "\n";
    long c = 5324432, d = 6234234;
    cout << c << "\t" << d << "\t\t";
    swaps(c, d);
    cout << c << "\t" << d << "\n";
    char e = 'R', f = 'S';
    cout << e << "\t" << f << "\t\t";
    swaps(e, f);
    cout << e << "\t" << f << "\n";
    return 0;
}
