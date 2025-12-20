#include <iostream>
using namespace std;

class Student
{
	string name;
	int roll;
	double* grades;
	public:
	Student (string n, int r, double g[])
	{
		name = n;
		roll = r;
		grades = new double[5];
		for (int i = 0; i < 5; i++)
			grades[i] = g[i]; 
	}
	char averageGrade()
	{
		double avg = 0.0;
		for (int i = 0; i < 5; i++)
			avg += grades[i] / 5;
		if (avg >= 90)
			return 'A';
		if (avg >= 80)
			return 'B';
		if (avg >= 70)
			return 'C';
		if (avg >= 60)
			return 'D';
		if (avg >= 50)
			return 'E';
		return 'F';
	}
	void display()
	{
		cout << "Name: " << name << "\nRoll Number: " << roll << "\nAverage Grade: " << averageGrade() << "\n";
	}
};

int main()
{
	string n;
	int r;
	double *g = new double[5];
	cout << "Name: ";
	cin >> n;
	cout << "Roll: ";
	cin >> r;
	cout << "Grades: ";
	for (int i = 0; i < 5; i++)
		cin >> g[i];
	Student* obj = new Student(n, r, g);
	obj->display();
}
