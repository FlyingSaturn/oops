#include <iostream>
#include <string>
#include <vector>
#include <map> 

using namespace std;

class Person
{
protected: 
    string name;
    int age;

public:
    Person(string nam, int ag) : name(nam), age(ag)
    {
    }

    virtual ~Person() {} 

    virtual void showDetails() = 0;

    string getName() {
        return name;
    }
};

class Doctor : public Person
{
protected:
    string specialization;
    double fee;

public:
    Doctor(string nam, int ag, string sp, double f)
        : Person(nam, ag), specialization(sp), fee(f)
    {
    }

    void showDetails() override
    {
        cout << "Name: " << name << ", Age: " << age << endl;
        cout << "Specialization: " << specialization << ", Fee: " << fee << endl;
    }

    string getSpecialization() {
        return specialization;
    }

    virtual double getTreatmentCost()
    {
        return fee;
    }
};

class Patient : public Person
{
protected:
    string disease;
    double treatmentCost; 

public:
    Patient(string nam, int ag, string dis)
        : Person(nam, ag), disease(dis), treatmentCost(0)
    {
    }

    void showDetails() override
    {
        cout << "Name: " << name << ", Age: " << age << endl;
        cout << "Disease: " << disease << endl;
    }

    string getDisease() {
        return disease;
    }
}; 

class SpecialistDoctor : public Doctor
{
private: 
    unsigned int experienceYears;

public:
    SpecialistDoctor(string nam, int ag, string sp, double f, unsigned int exp)
        : Doctor(nam, ag, sp, f), experienceYears(exp)
    {
    }

    void showDetails() override
    {
        cout << "Name: " << name << ", Age: " << age << endl;
        cout << "Specialization: " << specialization << ", Fee: " << fee << endl;
        cout << "Experience: " << experienceYears << " years" << endl;
    }

    double getTreatmentCost() override
    {
        return fee + (experienceYears * 100);
    }
}; 


int main()
{
    map<string, Doctor*> doctorMap;

    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        string nam, sp;
        int ag, exp;
        double fee;
        cin >> nam >> ag >> sp >> fee >> exp;

        doctorMap[sp] = new SpecialistDoctor(nam, ag, sp, fee, exp);
    }

    int m;
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        string nam, dis;
        int ag;
        cin >> nam >> ag >> dis;

        Patient p(nam, ag, dis);

        if (doctorMap.count(p.getDisease()))
        {
            Doctor* assignedDoc = doctorMap[p.getDisease()];

            cout << "Patient Name: " << p.getName() << endl;
            cout << "Disease: " << p.getDisease() << endl;
            cout << "Allocated Doctor: " << assignedDoc->getName() << endl;
            cout << "Specialization: " << assignedDoc->getSpecialization() << endl;
            cout << "Treatment Cost: " << assignedDoc->getTreatmentCost() << endl;
        }
        else
        {
            cout << "No specialist available for " << p.getDisease() << endl;
        }

        if (i < m - 1) {
            cout << endl;
        }
    }

    for (auto& pair : doctorMap)
    {
        delete pair.second; 
    }
    
    return 0;
}
