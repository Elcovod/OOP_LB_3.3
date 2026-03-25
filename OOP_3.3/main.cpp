#include "Money.h"
#include "MoneyPublic.h"
#include "MoneyPrivate.h"
#include <iostream>
#define NOGDI
#include <windows.h>
#include <string>

using namespace std;

// Для демонстрації розміру класу з вимкненим вирівнюванням пам'яті
#pragma pack(push, 1)
class MoneyPacked : public MoneyPublic {};
#pragma pack(pop)

// Функція, що отримує і повертає об'єкт базового класу (принцип підстановки)
Money getMoney(Money m) {
    return m;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "=== Лабораторна робота 3.3 (Завдання А) ===" << endl;
    cout << "=== Базовий клас: Money | Відкритий: MoneyPublic | Закритий: MoneyPrivate ===" << endl << endl;

    // --- 1. Різні способи створення об'єктів ---
    cout << "--- 1. Конструктори ---" << endl;

    Money m1;                                                      // без параметрів
    Money m2(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);        // з параметрами (100 грн)
    Money m3(m2);                                                  // копіювання

    MoneyPublic mp1;                                               // без параметрів
    MoneyPublic mp2(1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0); // з параметрами (500 грн 50 коп)
    MoneyPublic mp3(mp2);                                          // копіювання

    MoneyPrivate mpr1;                                             // без параметрів
    MoneyPrivate mpr2(0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0); // з параметрами (200 грн 25 коп)
    MoneyPrivate mpr3(mpr2);                                       // копіювання

    // Виведення через метод Display() для базового
    cout << "Базовий клас (через Display): "; m2.Display();


    // --- 2. Оператор << ---
    cout << "\n--- 2. Виведення через оператор << ---" << endl;
    cout << "Money m2:           " << m2 << endl;
    cout << "MoneyPublic mp2:    " << mp2 << endl;
    cout << "MoneyPrivate mpr2:  " << mpr2 << endl;


    // --- 3. Перетворення до рядка ---
    cout << "\n--- 3. Перетворення до рядка (operator string) ---" << endl;
    string sm = m2.toString(); // У базового використовуємо метод
    string sp = static_cast<string>(mp2);
    string spr = static_cast<string>(mpr2);
    cout << "Базовий об'єкт:   " << sm << endl;
    cout << "Public об'єкт:    " << sp << endl;
    cout << "Private об'єкт:   " << spr << endl;


    // --- 4. Арифметичні операції ---
    cout << "\n--- 4. Арифметичні операції (+, -, *) ---" << endl;
    MoneyPublic mp_sum = mp2 + mp3;
    cout << "Додавання (mp2 + mp3): " << mp_sum << endl;

    MoneyPrivate mpr_mul = mpr2 * 2.5;
    cout << "Множення (mpr2 * 2.5): " << mpr_mul << endl;

    MoneyPublic mp_sub = mp_sum - mp2;
    cout << "Віднімання (mp_sum - mp2): " << mp_sub << endl;


    // --- 5. Унарні операції та Getters ---
    cout << "\n--- 5. Унарні операції (++, --) та Getters ---" << endl;
    cout << "Кількість купюр 500 грн у mp2: " << mp2.getB500() << endl;

    // Для MoneyPrivate геттери недоступні через закрите успадкування!
    // cout << mpr2.getB200(); // ПОМИЛКА КОМПІЛЯЦІЇ

    cout << "До інкременту: " << mp2 << endl;
    mp2++;
    cout << "Після mp2++:   " << mp2 << endl;
    mp2--;
    cout << "Після mp2--:   " << mp2 << endl;


    // --- 6. Масиви об'єктів ---
    cout << "\n--- 6. Статичний масив об'єктів (MoneyPublic) ---" << endl;
    MoneyPublic arrPub[2] = {
        MoneyPublic(0, 0, 1, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0), // 100 грн
        MoneyPublic(0, 0, 0, 1, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0)  // 50 грн
    };
    for (int i = 0; i < 2; i++)
        cout << "arrPub[" << i << "] = " << arrPub[i] << endl;

    cout << "\n--- 6. Динамічний масив об'єктів (MoneyPrivate) ---" << endl;
    MoneyPrivate* arrPriv = new MoneyPrivate[2];
    arrPriv[0] = MoneyPrivate(0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); // 20 грн
    arrPriv[1] = MoneyPrivate(0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0); // 10 грн
    for (int i = 0; i < 2; i++)
        cout << "arrPriv[" << i << "] = " << arrPriv[i] << endl;
    delete[] arrPriv;


    // --- 7. Принцип підстановки ---
    cout << "\n--- 7. Принцип підстановки ---" << endl;

    // ПРИМІТКА: Підстановка працює ЛИШЕ для відкритого успадкування (MoneyPublic).
    // MoneyPrivate не можна передати як Money, бо успадкування закрите (порушується IS-A).
    Money result = getMoney(mp2); // MoneyPublic -> Money
    cout << "Об'єкт MoneyPublic переданий як Money: " << result << endl;

    // Вказівник базового класу на похідний об'єкт
    Money* ptr = new MoneyPublic(0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0); // 2 грн
    cout << "Money* -> MoneyPublic: " << *ptr << endl;
    delete ptr;


    // --- 8. Введення з клавіатури ---
    cout << "\n--- 8. Введення з клавіатури ---" << endl;
    MoneyPrivate userMoney;
    cin >> userMoney;
    cout << "Введені дані: " << userMoney << endl;


    // --- 9. Демонстрація розмірів (#pragma pack) ---
    cout << "\n--- 9. Демонстрація розмірів (#pragma pack) ---" << endl;
    cout << "Розмір звичайного класу MoneyPublic:    " << sizeof(MoneyPublic) << " байт" << endl;
    cout << "Розмір класу в режимі #pragma pack(1):  " << sizeof(MoneyPacked) << " байт" << endl;

    cout << "\n=== Кінець програми ===" << endl;
    return 0;
}