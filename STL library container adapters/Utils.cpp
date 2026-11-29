#include "Utils.h"
#include <iostream>
#include <limits>
#include <conio.h>
#include <windows.h>

using namespace std;

int getSafeInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return value;
        }
        cout << "Ошибка! Введите целое число";
        if (minVal > -2000000000 && maxVal < 2000000000) {
            cout << " от " << minVal << " до " << maxVal;
        }
        cout << ".\n";
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }
}

double getSafeDouble(const string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return value;
        }
        cout << "Ошибка! Введите корректное число.\n";
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }
}

string getSafeString(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty()) {
            return value;
        }
        cout << "Ошибка! Строка не может быть пустой.\n";
    }
}

void waitForKey() {
    cout << "\nНажмите любую клавишу для продолжения...";
    (void)_getch();
}

void setConsoleColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}
