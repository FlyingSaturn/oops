#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string name;
    int age;

public:
    Person(string n, int a) : name(n), age(a) {}
};

class Teacher : virtual public Person {
protected:
    int employeeID;
    string subject;

public:
    Teacher(string n, int a, int id, string sub) 
        : Person(n, a), employeeID(id), subject(sub) {}
};

class Researcher : virtual public Person {
protected:
    string researchArea;
    string publications;

public:
    Researcher(string n, int a, string area, string pubs) 
        : Person(n, a), researchArea(area), publications(pubs) {}
};

class Professor : public Teacher, public Researcher {
public:
    Professor(string n, int a, int id, string sub, string area, string pubs)
        : Person(n, a), Teacher(n, a, id, sub), Researcher(n, a, area, pubs) {}

    void displayDetails() {
        cout << "--- Professor Details ---" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Employee ID: " << employeeID << endl;
        cout << "Subject: " << subject << endl;
        cout << "Research Area: " << researchArea << endl;
        cout << "Publications: " << publications << endl;
        cout << "-------------------------" << endl;
    }
};

int main() {
    Professor prof("Dr. Smith", 45, 101, "Computer Science", "AI & Robotics", "12 International Papers");
    prof.displayDetails();

    return 0;
}
