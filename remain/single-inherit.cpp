#include <iostream>
using namespace std;

class Person
{
	string name;
	int age;
public:
	Person(string n1, int a) : name(n1), age(a) 
	{
		cout << "Name: " << n1 << "\n";
		cout << "Age: " << a << "\n";
	}
};

class Student : public Person
{
	int marks;
public:
	Student(string n1, int a, int m) : Person(n1, a), marks(m) 
	{
		cout << "Marks: " << m << "\n";
	}
};

int main()
{
	Student("Alex", 12, 95);
}
