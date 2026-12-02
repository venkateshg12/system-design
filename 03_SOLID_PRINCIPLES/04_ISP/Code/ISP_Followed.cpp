#include <iostream>
#include <vector>

using namespace std;

// Base interface: the ONE capability every shape has.
class Shape {
public:
    virtual double area() = 0;
    virtual ~Shape() {}   // Virtual destructor for safe polymorphic deletion.
};

// 2D shapes need nothing beyond area(), so this adds no methods.
// It still exists so code can ask specifically for "a 2D shape".
class TwoDimensionalShape : public Shape {
};

// 3D shapes get area() from Shape and add volume().
class ThreeDimensionalShape : public Shape {
public:
    virtual double volume() = 0;
};

// Square implements only the 2D interface - no volume() forced on it.
class Square : public TwoDimensionalShape {
private:
    double side;

public:
    Square(double s) : side(s) {}

    double area() override {
        return side * side;
    }
};

// Rectangle implements only the 2D interface.
class Rectangle : public TwoDimensionalShape {
private:
    double length, width;

public:
    Rectangle(double l, double w) : length(l), width(w) {}

    double area() override {
        return length * width;
    }
};

// Cube implements the 3D interface, so it has both area() and volume().
class Cube : public ThreeDimensionalShape {
private:
    double side;

public:
    Cube(double s) : side(s) {}

    double area() override {
        return 6 * side * side;
    }

    double volume() override {
        return side * side * side;
    }
};

int main() {
    // Stack objects: destroyed automatically, no delete needed.
    Square square(5);
    Rectangle rectangle(4, 6);
    Cube cube(3);

    cout << "Square Area: " << square.area() << endl;
    cout << "Rectangle Area: " << rectangle.area() << endl;
    cout << "Cube Area: " << cube.area() << endl;
    cout << "Cube Volume: " << cube.volume() << endl;

    // square.volume();  // Compile-time error: 2D shapes have no volume().

    /*
    Because every shape shares the common Shape interface,
    2D and 3D shapes can be handled together wherever
    only area() is needed.
    */
    vector<Shape*> allShapes = {&square, &rectangle, &cube};

    double totalArea = 0;
    for (Shape* s : allShapes) {
        totalArea += s->area();
    }
    cout << "Total Area of all shapes: " << totalArea << endl;

    return 0;
}
