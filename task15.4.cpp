#include <iostream>
#include <cmath>
#include <stdexcept>

// === КЛАС ТОЧКА ===
class Point2D {
public:
    double x, y;
    Point2D(double x_val = 0, double y_val = 0) : x(x_val), y(y_val) {}
    void print() const { std::cout << "(" << x << ", " << y << ")"; }
};

// === КЛАС ВІДРІЗОК ===
class Segment {
private:
    Point2D p1, p2;

public:
    Segment(Point2D a, Point2D b) : p1(a), p2(b) {
        if (length() == 0) {
            throw std::invalid_argument("Помилка: Точки збігаються, довжина відрізка не може бути 0!");
        }
    }

    double length() const {
        return std::sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
    }

    Point2D middle() const {
        return Point2D((p1.x + p2.x) / 2.0, (p1.y + p2.y) / 2.0);
    }

    // Метод перетину двох відрізків (повертає точку або кидає виняток, якщо перетину немає)
    Point2D intersect(const Segment& other) const {
        double s1_x = p2.x - p1.x; double s1_y = p2.y - p1.y;
        double s2_x = other.p2.x - other.p1.x; double s2_y = other.p2.y - other.p1.y;

        double s = (-s1_y * (p1.x - other.p1.x) + s1_x * (p1.y - other.p1.y)) / (-s2_x * s1_y + s1_x * s2_y);
        double t = ( s2_x * (p1.y - other.p1.y) - s2_y * (p1.x - other.p1.x)) / (-s2_x * s1_y + s1_x * s2_y);

        if (s >= 0 && s <= 1 && t >= 0 && t <= 1) {
            return Point2D(p1.x + (t * s1_x), p1.y + (t * s1_y));
        }
        throw std::runtime_error("Відрізки не перетинаються (порожній відрізок/точка).");
    }
};

// === КЛАС ТРИКУТНИК ===
class Triangle {
private:
    Point2D a, b, c;
    double side_len(Point2D p1, Point2D p2) const {
        return std::sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
    }

public:
    Triangle(Point2D p1, Point2D p2, Point2D p3) : a(p1), b(p2), c(p3) {
        double ab = side_len(a, b);
        double bc = side_len(b, c);
        double ca = side_len(c, a);
        if (ab + bc <= ca || ab + ca <= bc || bc + ca <= ab) {
            throw std::invalid_argument("Помилка: Трикутник із такими вершинами не існує!");
        }
    }

    double perimeter() const {
        return side_len(a, b) + side_len(b, c) + side_len(c, a);
    }

    double area() const {
        double p = perimeter() / 2.0;
        return std::sqrt(p * (p - side_len(a, b)) * (p - side_len(b, c)) * (p - side_len(c, a)));
    }
};

int main() {
    try {
        Point2D t1(0, 0), t2(4, 0), t3(0, 3);
        
        Segment s1(t1, t2);
        std::cout << "Довжина відрізка s1: " << s1.length() << "\n";
        std::cout << "Середина відрізка s1: "; s1.middle().print(); std::cout << "\n\n";

        Triangle tri(t1, t2, t3);
        std::cout << "Периметр трикутника: " << tri.perimeter() << "\n";
        std::cout << "Площа трикутника: " << tri.area() << "\n";

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
