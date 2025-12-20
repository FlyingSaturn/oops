#include <iostream>
using namespace std;

int main()
{
	int *a = new int[5];
	if (a == nullptr)
	{
		cout << "Allocation failure.\n";
		return 0;
	}
	cout << "Enter the 5 numbers: ";
	for (int i = 0; i < 5; i++)
		cin >> a[i];
	cout << "The numbers are: ";
	for (int i = 0; i < 5; i++)
	{
		if (i != 0)
			cout << ", ";
		cout << a[i];
	}
	cout << "\n";
	delete[] a;
	a = nullptr;
	return 0;
}
