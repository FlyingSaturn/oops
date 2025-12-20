#include <iostream>
using namespace std;

int main()
{
	int *abc = new int;
	if (abc == nullptr)
	{
		cout << "Allocation failure.\n";
		return 0;
	}
	*abc = 3498;
	cout << *abc << "\n";
	delete abc;
	abc = nullptr;
	return 0;
}
