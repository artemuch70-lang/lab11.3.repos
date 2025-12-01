// Lab 11.3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <windows.h>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Product {
    string name;
    double price;
    double amount;
    string unit;
};

//---------------------------------------------------

void addProduct() {
    Product p;
    cout << "Введіть назву товару: ";
    cin >> p.name;

    cout << "Вартість одиниці: ";
    cin >> p.price;

    cout << "Кількість: ";
    cin >> p.amount;

    cout << "Одиниця вимірювання: ";
    cin >> p.unit;

    ofstream f("products.txt", ios::app);

    if (!f) {
        cout << "Помилка відкриття файла!\n";
        return;
    }

    f << p.name << " "
        << p.price << " "
        << p.amount << " "
        << p.unit << "\n";

    f.close();
    cout << "Товар додано!\n\n";
}

//---------------------------------------------------

vector<Product> readAll() {
    ifstream f("products.txt");

    vector<Product> arr;
    Product p;

    while (f >> p.name >> p.price >> p.amount >> p.unit) {
        arr.push_back(p);
    }
    return arr;
}

//---------------------------------------------------

void viewAll() {
    vector<Product> arr = readAll();
    if (arr.empty()) {
        cout << "Файл порожній або відсутній.\n";
        return;
    }

    cout << "\n----- Список товарів -----\n";
    for (const auto& p : arr) {
        cout << p.name << " | " << p.price << " грн | "
            << p.amount << " " << p.unit << "\n";
    }
    cout << "---------------------------\n\n";
}

//---------------------------------------------------

void findByName() {
    string name;
    cout << "Введіть назву товару: ";
    cin >> name;

    vector<Product> arr = readAll();
    bool found = false;

    for (const auto& p : arr) {
        if (p.name == name) {
            cout << "\nЗНАЙДЕНО:\n";
            cout << p.name << " | " << p.price << " грн | "
                << p.amount << " " << p.unit << "\n\n";
            found = true;
        }
    }

    if (!found)
        cout << "Товар не знайдено.\n\n";
}

//---------------------------------------------------

void findByPriceRange() {
    double a, b;
    cout << "Введіть нижню межу: ";
    cin >> a;
    cout << "Введіть верхню межу: ";
    cin >> b;

    vector<Product> arr = readAll();
    bool found = false;

    cout << "\nТовари у діапазоні " << a << " - " << b << " грн:\n";

    for (const auto& p : arr) {
        if (p.price >= a && p.price <= b) {
            cout << p.name << " | " << p.price << " грн | "
                << p.amount << " " << p.unit << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "Немає товарів у цьому діапазоні.\n";

    cout << endl;
}

//---------------------------------------------------

int main() {
    int choice;

    do {
        SetConsoleCP(1251);        // для вводу українських символів
        SetConsoleOutputCP(1251);  // для виводу українських символів

        cout << "МЕНЮ:\n";
        cout << "1 – Додати товар\n";
        cout << "2 – Переглянути список\n";
        cout << "3 – Пошук за назвою\n";
        cout << "4 – Пошук за діапазоном цін\n";
        cout << "0 – Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: addProduct(); break;
        case 2: viewAll(); break;
        case 3: findByName(); break;
        case 4: findByPriceRange(); break;
        case 0: cout << "Вихід...\n"; break;
        default: cout << "Неправильний вибір!\n";
        }

    } while (choice != 0);

    return 0;
}
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
