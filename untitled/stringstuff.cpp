#include <iostream>
#include <cstring>
using namespace std;

class String
{
    char* str;
    int len;
public:
    String() : len(0)
    {
        str = new char[1];
        str[0] = '\0';
    }

    String(const char* s) : len(strlen(s))
    {
        str = new char[len + 1];
        strcpy(str, s);
    }

    String(const String &other)
    {
        len = other.len;
        str = new char[len + 1];
        strcpy(str, other.str);
    }

    ~String()
    {
        delete[] str;
    }

    String operator+(const String& other) const
    {
        int newLen = len + other.len;
        char *newStr = new char[newLen + 1];
        strcpy(newStr, str);
        strcat(newStr, other.str);
        String temp(newStr);
        delete[] newStr;
        return temp;
    }

    int operator-(const String& other) const
    {
        return len - other.len;
    }

    bool operator<(const String& other) const
    {
        return strcmp(str, other.str) < 0;
    }

    void display()
    {
        cout << str << "\n";
    }
};

int main()
{
    String s1("Hello");
    String s2("World");

    cout << "S1: "; s1.display();
    cout << "S2: "; s2.display();

    // Test + (Concatenation)
    String s3 = s1 + s2;
    cout << "S1 + S2: "; s3.display();

    // Test - (Length Difference)
    // "Hello" (5) - "World" (5) = 0
    cout << "Length Diff (S1 - S2): " << (s1 - s2) << "\n";

    // Test < (Comparison)
    if (s1 < s2) {
        cout << "S1 comes before S2 in dictionary.\n";
    } else {
        cout << "S2 comes before S1 in dictionary.\n";
    }
    return 0;
}
