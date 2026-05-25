#include <iostream>
#include <vector>
#include <cmath>
#include <string>

class Point {
private:
    double x;
    double y;
    static int vertex_count; // Статичний член-лічильник

public:
    Point(double x_val = 0, double y_val = 0) : x(x_val), y(y_val) {
        vertex_count++;
    }

    // Деструктор зменшує лічильник при видаленні об'єкта
    ~Point() {
        vertex_count--;
    }

    double get_x() const { return x; }
    double get_y() const { return y; }

    // Статичний метод для отримання кількості вершин
    static int counter() {
        return vertex_count;
    }

    // Метод для обчислення відстані між двома точками
    double distance_to(const Point& other) const {
        return std::sqrt((x - other.x) * (x - other.x) + (y - other.y) * (y - other.y));
    }
};

// Ініціалізація статичного члена
int Point::vertex_count = 0;

int main() {
    std::vector<Point> polygon;
    std::string answer;

    std::cout << "--- Введення вершин багатокутника ---\n";
    while (true) {
        double x, y;
        std::cout << "Введіть координати точки (x y): ";
        std::cin >> x >> y;
        
        polygon.push_back(Point(x, y));

        std::cout << "Ввести вершину? (Так/Ні): ";
        std::cin >> answer;
        if (answer == "Ні" || answer == "ні" || answer == "No" || answer == "no") {
            break;
        }
    }

    std::cout << "\nІнформація за допомогою статичного методу counter():\n";
    std::cout << "Кількість вершин у багатокутнику: " << Point::counter() << "\n";

    // Обчислення периметра багатокутника
    double perimeter = 0;
    size_t n = polygon.size();
    if (n > 1) {
        for (size_t i = 0; i < n; ++i) {
            perimeter += polygon[i].distance_to(polygon[(i + 1) % n]);
        }
        std::cout << "Периметр багатокутника: " << perimeter << std::endl;
    } else {
        std::cout << "Для обчислення периметра потрібно мінімум 2 вершини.\n";
    }

    return 0;
}
