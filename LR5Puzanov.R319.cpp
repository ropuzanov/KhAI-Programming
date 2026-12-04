#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
using namespace std;

// Функція коректного введення цілого числа.
int readInt(const string& message, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minValue && value <= maxValue) return value;
        cout << "Помилка! Введіть ціле число від " << minValue
             << " до " << maxValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Функція коректного введення дійсного числа.
double readDouble(const string& message, double minValue, double maxValue) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && isfinite(value) &&
            value >= minValue && value <= maxValue) return value;
        cout << "Помилка! Введіть число в межах [" << minValue
             << "; " << maxValue << "].\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Завдання 1, варіант 22 (таблиця 1).
// Перевіряється належність точки зеленим ділянкам у I та III квадрантах.
// Межі області: квадрат зі стороною a, діагональ y=x та коло радіуса r.
bool isGreenRegion(double x, double y, double a, double r) {
    const double half = a / 2.0;
    bool insideSquare = (x >= -half && x <= half &&
                         y >= -half && y <= half);
    bool inFirstWedge = (x >= 0 && y >= 0 && y <= x);
    bool inThirdWedge = (x <= 0 && y <= 0 && y >= x);
    bool outsideCircle = (x * x + y * y >= r * r);
    return insideSquare && (inFirstWedge || inThirdWedge) && outsideCircle;
}

void task1() {
    cout << "\n--- Завдання 1. Figure 22 ---\n";
    double a = readDouble("Сторона квадрата a (>0): ", 0.000001, 1e6);
    double r = readDouble("Радіус кола r (>0): ", 0.000001, a);
    int n = readInt("Кількість точок n: ", 1, 100000);
    int count = 0;
    for (int i = 1; i <= n; ++i) {
        double x = readDouble("x[" + to_string(i) + "] = ", -a, a);
        double y = readDouble("y[" + to_string(i) + "] = ", -a, a);
        if (isGreenRegion(x, y, a, r)) ++count;
    }
    cout << "Кількість точок у зеленій області: " << count << "\n";
}

// Завдання 2, варіант 22 (таблиця 2).
// За умовою обчислюється ln(|cos(x)-1|) - сума.
// Модуль використано, оскільки cos(x)-1 <= 0 для дійсного x.
void task2() {
    cout << "\n--- Завдання 2. Series 22 ---\n";
    const double pi = acos(-1.0);
    double x = readDouble("Введіть x (радіани, 0 < x <= 2*pi): ",
                          0.000001, 2.0 * pi);
    double base = cos(x) - 1.0;
    if (fabs(base) <= 1.0) {
        cout << "Для цього x умова |cos(x)-1| > 1 не виконується.\n";
        return;
    }
    int n = readInt("Введіть натуральне n: ", 1, 100000);
    double sum = 0.0;
    double power = base; // base^1
    cout << "Кожний третій елемент суми:\n";
    for (int k = 1; k <= n; ++k) {
        double term = pow(-1.0, k) / (k * power);
        sum += term;
        if (k % 3 == 0) cout << "k = " << k << ", u = " << term << "\n";
        power *= base;
    }
    double result = log(fabs(base)) - sum;
    cout << setprecision(12) << "Значення виразу: " << result << "\n";
}

// Завдання 3, варіант 31 (таблиця 3):
// Sum (n+2)^3 / (x! * 2^(2n+1)), n=1..infinity.
// Для заданого натурального x факторіал x! є сталим множником.
// Члени обчислюються рекурентно, зупинка: |u_n| < epsilon.
void task3() {
    cout << "\n--- Завдання 3. Convergence 31 ---\n";
    int x = readInt("Введіть натуральне x для x!: ", 1, 20);
    double epsilon = readDouble("Точність epsilon (0 < epsilon < 1): ",
                                1e-15, 0.999999);
    long double factorial = 1.0L;
    for (int i = 2; i <= x; ++i) factorial *= i;

    long double n = 1.0L;
    long double term = 27.0L / (factorial * 8.0L); // n=1
    long double sum = 0.0L;
    int iterations = 0;
    cout << setprecision(15);
    while (fabsl(term) >= epsilon && iterations < 1000000) {
        sum += term;
        ++iterations;
        // u(n+1)/u(n) = ((n+3)/(n+2))^3 / 4
        term *= powl((n + 3.0L) / (n + 2.0L), 3.0L) / 4.0L;
        ++n;
    }
    cout << "Кількість доданків: " << iterations << "\n";
    cout << "Останній доданок, що не врахований: " << term << "\n";
    cout << "Сума ряду з точністю epsilon: " << sum << "\n";
    cout << "Висновок: ряд збігається (відношення сусідніх членів прямує до 1/4).\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== ЛАБОРАТОРНА РОБОТА №5 =====\n"
             << "1 - Завдання 1 (Figure 22)\n"
             << "2 - Завдання 2 (Series 22)\n"
             << "3 - Завдання 3 (Convergence 31)\n"
             << "0 - Вихід\n";
        choice = readInt("Ваш вибір: ", 0, 3);
        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 0: cout << "Завершення роботи.\n"; break;
        }
    } while (choice != 0);
    return 0;
}
