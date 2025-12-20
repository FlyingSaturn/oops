#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Figure {
protected:
    Figure() {
    }

public:
    virtual void draw() const = 0;

    virtual ~Figure() {
        cout << "[System] Destroying generic Figure..." << endl;
    }
};

class Close : public Figure {
protected:
    Close() {}

public:
    ~Close() override { cout << "[System] Destroying Close shape part..." << endl; }
};

class Open : public Figure {
protected:
    Open() {}

public:
    ~Open() override { cout << "[System] Destroying Open shape part..." << endl; }
};

class Line : public Open {
    double length;
public:
    Line(double l) : length(l) {
        cout << "[System] Constructed a Line." << endl;
    }

    void draw() const override {
        cout << "   -> Drawing a Line of length " << length << endl;
    }

    ~Line() override { cout << "[System] Destroying Line..." << endl; }
};

class Polygon : public Close {
protected:
    int sides;
    string name;

public:
    Polygon(int s, string n) : sides(s), name(n) {
        cout << "[System] Constructed a Polygon: " << name << endl;
    }

    void draw() const override {
        cout << "   -> Drawing a " << name << " with " << sides << " sides." << endl;
    }

    ~Polygon() override { cout << "[System] Destroying Polygon (" << name << ")..." << endl; }
};

class Ellipse : public Close {
    string name;
public:
    Ellipse(string n) : name(n) {
        cout << "[System] Constructed an Ellipse: " << name << endl;
    }

    void draw() const override {
        cout << "   -> Drawing an " << name << " (Curved shape)." << endl;
    }

    ~Ellipse() override { cout << "[System] Destroying Ellipse (" << name << ")..." << endl; }
};

int main() {
    cout << "=== Graphic Class Hierarchy initialized ===" << endl;

    Polygon triangle(3, "Triangle");
    Polygon rectangle(4, "Rectangle");
    Ellipse oval("Oval");
    Line myLine(10.5);

    cout << "\n--- Rendering Shapes ---" << endl;
    triangle.draw();
    rectangle.draw();
    oval.draw();
    myLine.draw();

    cout << "\n--- End of Scope (Destructors will fire now) ---" << endl;
    return 0;
}
