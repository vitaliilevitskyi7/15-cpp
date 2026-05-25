#include <iostream>
#include <fstream>
#include <vector>

class Polynomial {
private:
    int n;          // Кількість елементів масиву (степінь полінома + 1)
    double* coeffs; // Динамічний масив коефіцієнтів

public:
    // Конструктор за замовчуванням та з параметром
    Polynomial(int size = 1) : n(size) {
        coeffs = new double[n]();
    }

    // Копі-конструктор (глибоке копіювання)
    Polynomial(const Polynomial& other) : n(other.n) {
        coeffs = new double[n];
        for (int i = 0; i < n; ++i) {
            coeffs[i] = other.coeffs[i];
        }
    }

    // Деструктор
    ~Polynomial() {
        delete[] coeffs;
    }

    // Перевантаження оператора присвоювання (гарантує безпеку динамічної пам'яті)
    Polynomial& operator=(const Polynomial& other) {
        if (this == &other) return *this;
        delete[] coeffs;
        n = other.n;
        coeffs = new double[n];
        for (int i = 0; i < n; ++i) {
            coeffs[i] = other.coeffs[i];
        }
        return *this;
    }

    // Метод зміни конкретного коефіцієнта за номером
    void set_coef(int index, double val) {
        if (index >= 0 && index < n) {
            coeffs[index] = val;
        }
    }

    // Виведення полінома
    void print() const {
        for (int i = n - 1; i >= 0; --i) {
            std::cout << coeffs[i] << "*x^" << i;
            if (i > 0) std::cout << " + ";
        }
        std::cout << "\n";
    }

    // Дружні функції для роботи з бінарними файлами
    friend void save_to_binary(const std::string& filename, const Polynomial& p);
    friend void load_from_binary(const std::string& filename, Polynomial& p);
};

void save_to_binary(const std::string& filename, const Polynomial& p) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    out.write(reinterpret_cast<const char*>(&p.n), sizeof(p.n));
    out.write(reinterpret_cast<const char*>(p.coeffs), p.n * sizeof(double));
    out.close();
}

void load_from_binary(const std::string& filename, Polynomial& p) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    delete[] p.coeffs;
    in.read(reinterpret_cast<char*>(&p.n), sizeof(p.n));
    p.coeffs = new double[p.n];
    in.read(reinterpret_cast<char*>(p.coeffs), p.n * sizeof(double));
    in.close();
}

int main() {
    Polynomial p(3); // Поліном ступеня 2 (3 коефіцієнти)
    p.set_coef(0, 5); // 5
    p.set_coef(1, 2); // 2x
    p.set_coef(2, 1); // 1x^2

    std::cout << "Початковий поліном: "; p.print();
    save_to_binary("poly.bin", p);

    Polynomial p_loaded;
    load_from_binary("poly.bin", p_loaded);
    std::cout << "Зчитаний з бінарного файлу: "; p_loaded.print();

    return 0;
}
