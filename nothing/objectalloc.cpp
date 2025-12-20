#include <iostream>
using namespace std;

class Student
{
	int id;
	public:
		Student()
		{
			id = 0;
		}
		Student(int a)
		{
			id = a;
		}
		~Student()
		{
			cout << "Destructor called on Student(ID:" << id <<")\n";
		}
		void display()
		{
			cout << "ID: " << id << "\n";
		}
};

int main()
{
	Student *obj = new Student[5];
	int a;
	for (int i = 0; i < 5; i++)
	{
		cout << "Enter the ID of student " << (i + 1) << ": ";
		cin >> a;
		obj[i] = Student(a);
	}
	for (int i = 0; i < 5; i++)
	{
		cout << "Student " << i << ": ";
		obj[i].display();
	}
	delete[] obj;
	obj = nullptr;
	return 0;
}
