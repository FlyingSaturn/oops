#include <iostream>
#include <string>

using namespace std;

class Person 
{
protected:
    string name;

public:
    Person(const string& n) : name(n) 
    {
        cout << "  [CONSTRUCT Person]: " << name << endl;
    }
    virtual ~Person() 
    {
        cout << "  [DESTRUCT Person]: " << name << endl;
    }
    void printInfo() const 
    {
        cout << "Person Name: " << name << endl;
    }
};

class Student : virtual public Person 
{
protected:
    string studentID;

public:
    Student(const string& n, const string& id) : Person(n), studentID(id) 
    {
        cout << "    [CONSTRUCT Student]: " << studentID << endl;
    }
    ~Student() 
    {
        cout << "    [DESTRUCT Student]: " << studentID << endl;
    }
    void printInfo() const 
    {
        cout << "Student Name: " << name << ", ID: " << studentID << endl;
    }
};

class Staff : virtual public Person 
{
protected:
    string staffID;

public:
    Staff(const string& n, const string& id) : Person(n), staffID(id) 
    {
        cout << "    [CONSTRUCT Staff]: " << staffID << endl;
    }
    ~Staff() 
    {
        cout << "    [DESTRUCT Staff]: " << staffID << endl;
    }
    void printInfo() const 
    {
        cout << "Staff Name: " << name << ", ID: " << staffID << endl;
    }
};

class Researcher : public Staff 
{
private:
    string researchField;

public:
    Researcher(const string& n, const string& id, const string& field)
        : Person(n), Staff(n, id), researchField(field) 
    {
        cout << "      [CONSTRUCT Researcher]: " << researchField << endl;
    }
    ~Researcher() 
    {
        cout << "      [DESTRUCT Researcher]: " << researchField << endl;
    }
    void printInfo() const 
    {
        cout << "Researcher Name: " << name << ", ID: " << staffID 
                  << ", Field: " << researchField << endl;
    }
};

class TeachingAssistant : public Student, public Staff 
{
private:
    string course;

public:
    TeachingAssistant(const string& n, const string& s_id, const string& st_id, const string& c)
        : Person(n), Student(n, s_id), Staff(n, st_id), course(c) 
    {
        cout << "      [CONSTRUCT TeachingAssistant]: " << course << endl;
    }
    ~TeachingAssistant() 
    {
        cout << "      [DESTRUCT TeachingAssistant]: " << course << endl;
    }

    void printInfo() const 
    {
        cout << "TA Name: " << name << ", StudentID: " << studentID
                  << ", StaffID: " << staffID << ", Course: " << course << endl;
    }
};

class FundingAgency 
{
protected:
    string agencyName;
public:
    FundingAgency(const string& n) : agencyName(n) 
    {
    }
    void printInfo() const 
    { 
        cout << "Funding Agency: " << agencyName << endl; 
    }
};

class Project 
{
protected:
    string projectName;
public:
    Project(const string& n) : projectName(n) 
    {
    }
    void printInfo() const 
    { 
        cout << "Project: " << projectName << endl; 
    }
};


int main() 
{
    cout << "--- 1. Demonstrating Single Inheritance (Researcher) ---" << endl;
    {
        Researcher r("Dr. Ada Lovelace", "S404", "Computer Science");
        r.printInfo();
    } 

    cout << "\n--- 2. Demonstrating Multiple Inheritance & Diamond Problem (TeachingAssistant) ---" << endl;
    {
        TeachingAssistant ta("Charlie Babbage", "U123", "S567", "CS101");
        ta.printInfo();
        
        cout << "Calling Student::printInfo():" << endl;
        ta.Student::printInfo();
        
        cout << "Calling Person::printInfo():" << endl;
        ta.Person::printInfo();

    } 

    return 0;
}


