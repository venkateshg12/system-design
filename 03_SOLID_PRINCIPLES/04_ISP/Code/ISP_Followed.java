import java.util.ArrayList;
import java.util.List;

// Base interface: the ONE capability every shape has.
interface Shape {
    double area();
}

// 2D shapes need nothing beyond area(), so this adds no methods.
// It still exists so code can ask specifically for "a 2D shape".
interface TwoDimensionalShape extends Shape {
}

// 3D shapes get area() from Shape and add volume().
interface ThreeDimensionalShape extends Shape {
    double volume();
}

// Square implements only the 2D interface - no volume() forced on it.
class Square implements TwoDimensionalShape {
    private final double side;

    public Square(double s) {
        this.side = s;
    }

    @Override
    public double area() {
        return side * side;
    }
}

// Rectangle implements only the 2D interface.
class Rectangle implements TwoDimensionalShape {
    private final double length, width;

    public Rectangle(double l, double w) {
        this.length = l;
        this.width  = w;
    }

    @Override
    public double area() {
        return length * width;
    }
}

// Cube implements the 3D interface, so it has both area() and volume().
class Cube implements ThreeDimensionalShape {
    private final double side;

    public Cube(double s) {
        this.side = s;
    }

    @Override
    public double area() {
        return 6 * side * side;
    }

    @Override
    public double volume() {
        return side * side * side;
    }
}

public class ISP_Followed {
    public static void main(String[] args) {
        TwoDimensionalShape square    = new Square(5);
        TwoDimensionalShape rectangle = new Rectangle(4, 6);
        ThreeDimensionalShape cube    = new Cube(3);

        System.out.println("Square Area: "    + square.area());
        System.out.println("Rectangle Area: " + rectangle.area());
        System.out.println("Cube Area: "      + cube.area());
        System.out.println("Cube Volume: "    + cube.volume());

        // square.volume();  // Compile-time error: 2D shapes have no volume().

        /*
        Because every shape shares the common Shape interface,
        2D and 3D shapes can be handled together wherever
        only area() is needed.
        */
        List<Shape> allShapes = new ArrayList<>();
        allShapes.add(square);
        allShapes.add(rectangle);
        allShapes.add(cube);

        double totalArea = 0;
        for (Shape s : allShapes) {
            totalArea += s.area();
        }
        System.out.println("Total Area of all shapes: " + totalArea);
    }
}
