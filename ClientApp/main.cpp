#include <iostream>
#include <Windows.h> // Тільки для налаштування кодування консолі
#include "ModelWindow.h" // Підключення заголовку нашої статичної бібліотеки

// Використовуємо простір імен бібліотеки
using namespace WindowSystem;
using namespace std;

int main() {
    // Налаштування кодування для коректного відображення кирилиці/спецсимволів
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== LIB DEMO: ModelWindow Class ===\n\n";

    // 1. Тест конструктора за замовчуванням
    cout << "[TEST 1] Creating Default Window...\n";
    ModelWindow w1;
    w1.Display();

    // 2. Тест параметризованого конструктора
    cout << "\n[TEST 2] Creating Custom Window (Browser)...\n";
    // 100, 100 - координати, 1024x768 - розмір
    ModelWindow w2("Google Chrome", 100, 100, 1024, 768, "White", true, true);
    w2.Display();

    // 3. Тест конструктора копіювання
    cout << "\n[TEST 3] Copying Window (w2 -> w3)...\n";
    ModelWindow w3 = w2;
    w3.ChangeColor("Dark Mode Black"); // Зміна копії не має впливати на оригінал
    w3.Display();

    cout << "Check original w2 (should be White): " << w2.toString() << "\n";

    // 4. Тест логіки переміщення та валідації
    cout << "\n[TEST 4] Movement & Validation Logic...\n";

    cout << " -> Trying to move w2 right by 500px (Allowed)...\n";
    w2.MoveHorizontal(500);

    cout << " -> Trying to move w2 down by 2000px (Forbidden - Out of Bounds)...\n";
    w2.MoveVertical(2000); // Це має викликати помилку в консолі

    w2.Display();

    // 5. Тест методів стану
    cout << "\n[TEST 5] Toggling State...\n";
    w1.ToggleVisible();
    w1.ToggleBorder();
    w1.Resize(1900, 1000); // Майже на весь екран
    w1.Display();

    // 6. Тест ручного введення (розкоментуйте для інтерактивної перевірки)
    /*
    cout << "\n[TEST 6] User Input...\n";
    ModelWindow wInput;
    wInput.Read();
    wInput.Display();
    */

    cout << "\n=== END OF DEMO ===\n";
    return 0;
}