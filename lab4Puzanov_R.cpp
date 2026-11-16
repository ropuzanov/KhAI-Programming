#include <iostream>
#include <cmath>

using namespace std;

// Оголошення функцій до main()
int RootCount(double a, double b, double c); // Функція для визначення кількості коренів
double DegToRad(double D);                   // Функція переведення градусів у радіани

void runProc27();                            // Процедура для запуску Proc27
void runProc41();                            // Процедура для запуску Proc41

// Завдання 2: Integer13 (функції введення, обчислення та виведення)
bool inputInteger13(int &pK);                // Функція введення з перевіркою
int calcInteger13(int pK);                   // Функція підрахунку (перестановка цифр)
void outputInteger13(int res);               // Функція виведення результату
void task_Int13();                           // Процедура-обгортка для Integer13

// Головне меню
void showMenu();

int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;
        
        // Перевірка коректності введення пункту меню
        if (cin.fail()) {
            cin.clear();
            cin.ignore(32767, '\n');
            cout << "Помилка введення! Будь ласка, введіть число від 1 до 3." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                runProc27();
                runProc41();
                break;
            case 2:
                task_Int13();
                break;
            case 3:
                cout << "Вихід з програми..." << endl;
                break;
            default:
                cout << "Невірний вибір! Оберіть пункт від 1 до 3." << endl;
        }
    } while (choice != 3);

    return 0;
}

// Визначення функцій після main ()

// Реалізація Proc27: визначення кількості коренів квадратного рівняння
int RootCount(double a, double b, double c) {
    double D = b * b - 4 * a * c; // Виправлено: додано знак множення та прибрано зайвий мінус
    if (D > 0) {
        return 2;
    } else if (D == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Процедура виконання Proc27 для трьох рівнянь
void runProc27() {
    cout << "\nЗавдання 1а: Proc27 (Кількість коренів рівнянь)" << endl;
    double a1, b1, c1, a2, b2, c2, a3, b3, c3;
    
    cout << "Введіть коефіцієнти 1-го рівняння (A B C, A != 0): ";
    cin >> a1 >> b1 >> c1;
    cout << "Введіть коефіцієнти 2-го рівняння (A B C, A != 0): ";
    cin >> a2 >> b2 >> c2;
    cout << "Введіть коефіцієнти 3-го рівняння (A B C, A != 0): ";
    cin >> a3 >> b3 >> c3;

    cout << "Кількість коренів 1-го рівняння: " << RootCount(a1, b1, c1) << endl;
    cout << "Кількість коренів 2-го рівняння: " << RootCount(a2, b2, c2) << endl;
    cout << "Кількість коренів 3-го рівняння: " << RootCount(a3, b3, c3) << endl;
}

// Реалізація Proc41: переведення градусів у радіани
double DegToRad(double D) {
    const double PI = 3.14;
    return D * PI / 180.0;
}

// Процедура виконання Proc41 для п'яти кутів
void runProc41() {
    cout << "\nЗавдання 1б: Proc41 (Градуси в радіани)" << endl;
    double d1, d2, d3, d4, d5;
    cout << "Введіть 5 кутів у градусах (0 <= D < 360): ";
    cin >> d1 >> d2 >> d3 >> d4 >> d5;

    cout << "Кут 1 у радіанах: " << DegToRad(d1) << endl;
    cout << "Кут 2 у радіанах: " << DegToRad(d2) << endl;
    cout << "Кут 3 у радіанах: " << DegToRad(d3) << endl;
    cout << "Кут 4 у радіанах: " << DegToRad(d4) << endl;
    cout << "Кут 5 у радіанах: " << DegToRad(d5) << endl;
}

// Функція введення для Integer13 з перевіркою на тризначність
bool inputInteger13(int &pK) {
    cout << "\nЗавдання 2: Integer13 (Перестановка цифр тризначного числа)" << endl;
    cout << "Введіть тризначне додатне число K (100 - 999): ";
    cin >> pK;
    
    if (cin.fail()) {
        cin.clear();
        cin.ignore(32767, '\n');
        return true; // помилка вводу
    }
    // Перевірка на діапазон тризначних чисел
    if (pK < 100 || pK > 999) {
        return true; 
    }
    return false;
}

// Функція обчислення Integer13: закреслюємо першу зліва і приписуємо справа
int calcInteger13(int pK) {
    int hundreds = pK / 100;      // перша цифра (сотні)
    int remainder = pK % 100;     // залишок (десятки та одиниці)
    return remainder * 10 + hundreds; // приписуємо сотні справа
}

// Функція виведення результату Integer13
void outputInteger13(int res) {
    cout << "Результат перестановки: " << res << endl;
}

// Процедура-обгортка для Завдання 2
void task_Int13() {
    int K;
    if (inputInteger13(K)) {
        cout << "Помилка: введено некоректні дані або число не є тризначним!" << endl;
    } else {
        int result = calcInteger13(K);
        outputInteger13(result);
    }
}

// Меню програми
void showMenu() {
    cout << "\n ГОЛОВНЕ МЕНЮ " << endl;
    cout << "1. Завдання 1 (Proc27 - корені рівнянь & Proc41 - градуси в радіани)" << endl;
    cout << "2. Завдання 2 (Integer13 - перестановка цифр з функціями)" << endl;
    cout << "3. Вихід" << endl;
    cout << "Оберіть номер завдання (1-3): ";
}