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

class Student : virtual public Person
{
	int marks;
public:
	Student(string n1, int a, int m) : Person(n1, a), marks(m) 
	{
		cout << "Marks: " << m << "\n";
	}
};

class Employee : virtual public Person
{
	double incentive;
public:
	Employee(string n1, int a, double i) : Person(n1, a), incentive(i) 
	{
		cout << "Incentive money: " << i << "\n";
	}
};

class Manager : public Student, public Employee
{
	bool goesFishing;
public:
	Manager(string n1, int a, int m, double i, bool gF) : Person(n1, a), Student(n1, a, m), Employee(n1, a, i), goesFishing(gF)
	{
		cout << "Goes Fishing: " << (goesFishing ? "Yes" : "No") << "\n";
	}
};

int main()
{
	Manager("Timothy", 21, 97, 2500.23, true);
}
