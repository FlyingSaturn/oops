#include <iostream>
using namespace std;

class Abc
{
	int a;
	public:
		Abc()
		{
			a = 1;
		}
		Abc(int abc)
		{
			a = abc;
		}
		~Abc()
		{
			cout << "Destructor called on obj" << a << "\n";
		}
		void display()
		{
			cout << "Value of a: " << a << "\n";
		}
};

int main()
{
	Abc *obj = new Abc();
	Abc *obj2 = new Abc(2);
	obj->display();
	obj2->display();
	delete obj;
	delete obj2;
	return 0;
}
