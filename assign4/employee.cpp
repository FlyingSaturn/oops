#include <iostream>
#include <cstring>
using namespace std;

class Employee
{
	int id;
	char *name;
public:
	Employee(int id1, const char* name1)
	{
		id = id1;
		name = new char[strlen(name1) + 1];
		strcpy(name, name1);
	}

	Employee(const Employee &other)
	{
		id = other.id;
		name = new char[strlen(other.name) + 1];
		strcpy(name, other.name);
	}

	~Employee()
	{
		delete[] name;
	}

	// class-specific operator new (single-object)
    static void* operator new(size_t sz) {
        cout << "Memory Allocated (size=" << sz << ")\n";
        // ask the global allocator for 'sz' bytes
        return ::operator new(sz);
    }

    // matching class-specific operator delete
    static void operator delete(void* ptr) noexcept {
        cout << "Memory Deallocated\n";
        ::operator delete(ptr);
    }

    void setName(const char* nm) {
        delete[] name;
        name = new char[strlen(nm) + 1];
        strcpy(name, nm);
    }

	void display() 
	{ 
		cout << id << ": " << name << '\n'; 
	}
};

int main()
{
	int id1;
	string name;
	Employee *obj1 = new Employee(101, "Alice");
	cout << "Original Employee:\n";
	obj1->display();

	Employee *obj2 = new Employee(*obj1);
	cout << "Copied Employee:\n";
	obj2->display();

	obj1->setName("Bob");

	cout << "\nAfter Modifying obj's name:\n";
	obj1->display();
	obj2->display();

	delete obj1;
	delete obj2;

	return 0;
}
