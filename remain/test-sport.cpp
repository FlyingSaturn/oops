#include <iostream>
using namespace std;

class Student {
protected:
    int roll_no;

public:
    void setRollNumber(int r) {
        roll_no = r;
    }

    void printRollNumber() {
        cout << "Roll Number: " << roll_no << endl;
    }
};

class Test : virtual public Student {
protected:
    float marks1, marks2;

public:
    void setMarks(float m1, float m2) {
        marks1 = m1;
        marks2 = m2;
    }

    void printMarks() {
        cout << "Marks in Subject 1: " << marks1 << endl;
        cout << "Marks in Subject 2: " << marks2 << endl;
    }
};

class Sports : virtual public Student {
protected:
    float sports_score;

public:
    void setSportsScore(float s) {
        sports_score = s;
    }

    void printSportsScore() {
        cout << "Sports Score: " << sports_score << endl;
    }
};

class Result : public Test, public Sports {
public:
    void display() {
        printRollNumber();
        printMarks();
        printSportsScore();
        float total = marks1 + marks2 + sports_score;
        cout << "Total Marks: " << total << endl;
    }
};

int main() {
    Result res;
    
    res.setRollNumber(101);
    res.setMarks(85.5, 90.0);
    res.setSportsScore(80.0);
    
    cout << "--- Student Result ---" << endl;
    res.display();

    return 0;
}
