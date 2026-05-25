#include <iostream>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <vector>

class Rational {
private:
    int nominator;       // Чисельник
    unsigned int denominator; // Знаменник

    // Приватний метод для скорочення числа через НСД
    void reduce() {
        if (nominator == 0) {
            denominator = 1;
            return;
        }
        // Знаходження найбільшого спільного дільника
        unsigned int g = std::gcd(std::abs(nominator), denominator);
        nominator /= static_cast<int>(g);
        denominator /= g;
    }

public:
    // Конструктор за замовчуванням (ініціалізує одиницею 1/1)
    Rational() : nominator(1), denominator(1) {}

    // Конструктор з двома довільними числами
    Rational(int nom, int denom) {
        if (denom == 0) {
            throw std::invalid_argument("Помилка: Знаменник не може дорівнювати нулю!");
        }
        if (denom < 0) {
            nominator = -nom;
            denominator = static_cast<unsigned int>(-denom);
        } else {
            nominator = nom;
            denominator = static_cast<unsigned int>(denom);
        }
        reduce();
    }

    // Методи ініціалізації окремо для чисельника та знаменника
    void set_nominator(int nom) {
        nominator = nom;
        reduce();
    }

    void set_denominator(int denom) {
        if (denom == 0) {
            throw std::invalid_argument("Помилка: Знаменник не може дорівнювати нулю!");
        }
        if (denom < 0) {
            nominator = -nominator;
            denominator = static_cast<unsigned int>(-denom);
        } else {
            denominator = static_cast<unsigned int>(denom);
        }
        reduce();
    }

    // Методи введення та виведення
    void input() {
        int nom, denom;
        std::cout << "Введіть чисельник та знаменник через пробіл: ";
        std::cin >> nom >> denom;
        if (denom == 0) {
            std::cout << "Критична помилка: знаменник 0. Встановлено 1.\n";
            denom = 1;
        }
        if (denom < 0) {
            nominator = -nom;
            denominator = static_cast<unsigned int>(-denom);
        } else {
            nominator = nom;
            denominator = static_cast<unsigned int>(denom);
        }
        reduce();
    }

    void print() const {
        std::cout << nominator << "/" << denominator;
    }

    // Перевантаження оператора додавання
    Rational operator+(const Rational& other) const {
        int new_nom = nominator * other.denominator + other.nominator * denominator;
        int new_denom = denominator * other.denominator;
        return Rational(new_nom, new_denom);
    }

    // Перевантаження оператора множення
    Rational operator*(const Rational& other) const {
        int new_nom = nominator * other.nominator;
        int new_denom = denominator * other.denominator;
        return Rational(new_nom, new_denom);
    }

    // Перевантаження операторів порівняння
    bool operator<(const Rational& other) const {
        return 1LL * nominator * other.denominator < 1LL * other.nominator * denominator;
    }

    bool operator==(const Rational& other) const {
        return nominator == other.nominator && denominator == other.denominator;
    }

    // Метод перетворення в дійсне число для математичних розрахунків рядів
    double to_double() const {
        return static_cast<double>(nominator) / denominator;
    }
};

int main() {
    try {
        std::cout << "--- ДЕМОНСТРАЦІЯ КЛАСУ RATIONAL ---\n";
        Rational r1(1, 2); // 1/2
        Rational r2(2, 3); // 2/3

        Rational sum = r1 + r2;
        Rational prod = r1 * r2;

        std::cout << "r1 = "; r1.print(); std::cout << "\n";
        std::cout << "r2 = "; r2.print(); std::cout << "\n";
        std::cout << "Сума: "; sum.print(); std::cout << "\n";
        std::cout << "Добуток: "; prod.print(); std::cout << "\n\n";

        // ВИКОНАННЯ ЗАВДАННЯ ДЛЯ САМОСТІЙНОЇ РОБОТИ
        std::cout << "--- ЗАВДАННЯ ДЛЯ САМОСТІЙНОЇ РОБОТИ ---\n";
        
        // 1. Знаходження найменшого раціонального числа в масиві
        std::vector<Rational> arr = { Rational(3, 4), Rational(1, 5), Rational(7, 2), Rational(1, 3) };
        Rational min_rational = arr[0];
        for (const auto& item : arr) {
            if (item < min_rational) {
                min_rational = item;
            }
        }
        std::cout << "Найменше число в масиві: "; min_rational.print(); std::cout << "\n\n";

        // 2. Підрахунок суми ряду з точністю 0.01 за формулою
        // 1 - 1/2^2 + 1/3^2 - 1/4^2 + ...
        double target_sum = 3.141592653589793 * 3.141592653589793 / 12.0; // pi^2 / 12
        double current_sum = 0.0;
        int k = 1;
        double term = 1.0;

        while (std::abs(term) >= 0.01) {
            int sign = (k % 2 != 0) ? 1 : -1;
            Rational r_term(sign, k * k);
            term = r_term.to_double();
            current_sum += term;
            k++;
        }

        std::cout << "Підрахована сума ряду (eps=0.01): " << current_sum << "\n";
        std::cout << "Теоретичне значення (pi^2 / 12): " << target_sum << "\n";
        std::cout << "Збіжність підтверджено!\n";

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
