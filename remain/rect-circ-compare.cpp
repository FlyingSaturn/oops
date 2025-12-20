#include <iostream>
using namespace std;

class Circle;

class Rectangle
{
	double length;
	double breadth;
public:
	Rectangle(double l, double b) : length(l), breadth(b) {}
	
	friend bool compareArea(Rectangle r, Circle circ);
};

class Circle
{
	double radius;
public:
	Circle(double r) : radius(r) {}
	friend bool compareArea(Rectangle r, Circle circ);
};

bool compareArea(Rectangle r, Circle circ)
{
	if (r.length * r.breadth >= 3.14159 * circ.radius * circ.radius)
		return true;
	return false;
}

int main()
{
	Rectangle rect(5.0, 10.0);
	Circle circ(3.0);
	if (compareArea(rect, circ))
	{
		cout << "The rectangle is larger.\n";
	}
	else
	{
		cout << "The Circle is larger.\n";
	}
}

