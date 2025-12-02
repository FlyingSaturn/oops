#include <iostream>
#include <string>
#include <iomanip> // For formatting currency

using namespace std;

//======================================================================
// 1. ABSTRACT BASE CLASS
//======================================================================

class Employee {
protected:
    string name;
    int id;

public:
    // Constructor to initialize common attributes
    Employee(string n, int i) : name(n), id(i) {}

    // VIRTUAL DESTRUCTOR
    // Crucial! When deleting a derived object via a base pointer,
    // this ensures the derived class's destructor is called first.
    virtual ~Employee() {
        cout << "[System] Deleting Employee: " << name << endl;
    }

    // PURE VIRTUAL FUNCTION
    // Makes this class "Abstract". It forces derived classes to
    // implement their own logic for salary calculation.
    virtual double calculateSalary() const = 0;

    // VIRTUAL FUNCTION
    // Can be overridden, but has a default implementation here
    // to print the common details.
    virtual void displayInfo() const {
        cout << "ID: " << id << " | Name: " << name;
    }
};

//======================================================================
// 2. DERIVED CLASSES
//======================================================================

// Full-time employees get a fixed salary + bonus
class FullTimeEmployee : public Employee {
private:
    double basicSalary;
    double bonus;

public:
    FullTimeEmployee(string n, int i, double salary, double b)
        : Employee(n, i), basicSalary(salary), bonus(b) {}

    // Destructor (for demonstration purposes)
    ~FullTimeEmployee() override {
        cout << "  -> Cleaning up FullTime resources for " << name << endl;
    }

    // Implementation of the pure virtual function
    double calculateSalary() const override {
        return basicSalary + bonus;
    }

    // Overriding displayInfo to add specific details
    void displayInfo() const override {
        Employee::displayInfo(); // Call base logic first
        cout << " | Type: Full-Time" << endl;
        cout << "   Basic: $" << basicSalary << " + Bonus: $" << bonus << endl;
    }
};

// Part-time employees get paid by the hour
class PartTimeEmployee : public Employee {
private:
    double hourlyRate;
    int hoursWorked;

public:
    PartTimeEmployee(string n, int i, double rate, int hours)
        : Employee(n, i), hourlyRate(rate), hoursWorked(hours) {}

    // Destructor
    ~PartTimeEmployee() override {
        cout << "  -> Cleaning up PartTime resources for " << name << endl;
    }

    // Implementation of the pure virtual function
    double calculateSalary() const override {
        return hourlyRate * hoursWorked;
    }

    // Overriding displayInfo
    void displayInfo() const override {
        Employee::displayInfo(); // Call base logic first
        cout << " | Type: Part-Time" << endl;
        cout << "   Rate: $" << hourlyRate << "/hr * Hours: " << hoursWorked << endl;
    }
};

//======================================================================
// 3. MAIN EXECUTION
//======================================================================

int main() {
    // Formatting for currency output
    cout << fixed << setprecision(2);

    const int EMP_COUNT = 3;

    // Array of Base Class Pointers
    // This allows us to store different types of employees in one list.
    Employee* staff[EMP_COUNT];

    // DYNAMIC BINDING
    // We are assigning derived objects to base class pointers.
    staff[0] = new FullTimeEmployee("Alice System", 101, 5000.00, 1000.00);
    staff[1] = new PartTimeEmployee("Bob Coder", 102, 50.00, 40);
    staff[2] = new FullTimeEmployee("Charlie Manager", 103, 7000.00, 2000.00);

    cout << "=== EMPLOYEE PAYROLL SYSTEM ===\n" << endl;

    // Polymorphic Loop
    for (int i = 0; i < EMP_COUNT; i++) {
        // 1. Call displayInfo() -> Resolves to the specific derived class method
        staff[i]->displayInfo();

        // 2. Call calculateSalary() -> Resolves to the specific formula
        double salary = staff[i]->calculateSalary();
        cout << "   Total Salary: $" << salary << "\n" << endl;
    }

    cout << "=== CLEANING UP MEMORY ===\n" << endl;

    // MEMORY CLEANUP
    // Because the base destructor is VIRTUAL, deleting the pointer
    // will correctly call the derived destructor first, then the base.
    for (int i = 0; i < EMP_COUNT; i++) {
        delete staff[i];
    }

    return 0;
}
