#include <iostream>
using namespace std;

class Person
{
protected:
	string name;
	int age;
	Person(string n1, int a) : name(n1), age(a) 
	{
		cout << "Name: " << n1 << "\nAge: " << a << "\n";
	}
};

class Student : private Person
{
	int marks;
public:
	Student(string n1, int a, int m) : Person(n1, a), marks(m) 
	{
		cout << "Marks: " << marks << "\n";
	}
};

class Teacher : private Person
{
	string subject;
public:
	Teacher(string n1, int a, string s) : Person(n1, a), subject(s)
	{
		cout << "Subject: " << subject << "\n";
	}
};

int main()
{
	cout << "==Student==\n";
	Student("Alex", 12, 95);
	cout << "==Teacher==\n";
	Teacher("Matthew", 24, "English");
}
