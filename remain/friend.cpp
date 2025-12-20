#include <iostream>
using namespace std;

class Sports;

class Student {
    int rollNo;
    float marks;

public:
    Student(int r, float m) {
        rollNo = r;
        marks = m;
    }

    friend void calculateTotal(Student s, Sports sp);
};

class Sports {
    float sportsMarks;

public:
    Sports(float s) {
        sportsMarks = s;
    }

    friend void calculateTotal(Student s, Sports sp);
};

void calculateTotal(Student s, Sports sp) {
    float total = s.marks + sp.sportsMarks;
    cout << "Roll Number: " << s.rollNo << endl;
    cout << "Academic Marks: " << s.marks << endl;
    cout << "Sports Marks: " << sp.sportsMarks << endl;
    cout << "Total Marks: " << total << endl;
}

int main() {
    Student stud(101, 85.5);
    Sports sport(10.0);

    calculateTotal(stud, sport);

    return 0;
}
