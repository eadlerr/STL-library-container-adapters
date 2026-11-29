#include "CompetitionManager.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

void printMainMenu() {
    string border = "+" + string(68, '-') + "+";
    cout << "\n" << border << "\n";
    cout << "| " << left << setw(67) << "         УЧЕТ УЧАСТНИКОВ СПОРТИВНЫХ МЕРОПРИЯТИЙ (STL)" << "|\n";
    cout << border << "\n";
    cout << "| " << left << setw(67) << "1. Просмотр состояния турнира (все 3 контейнера)" << "|\n";
    cout << "| " << left << setw(67) << "2. Очередь на регистрацию и допуск [queue - FIFO]" << "|\n";
    cout << "| " << left << setw(67) << "3. Стартовый протокол финалистов   [priority_queue]" << "|\n";
    cout << "| " << left << setw(67) << "4. Журнал выбывших и апелляций     [stack - LIFO]" << "|\n";
    cout << "| " << left << setw(67) << "5. Поиск и фильтрация участников" << "|\n";
    cout << "| " << left << setw(67) << "6. Работа с файлом данных (participants.txt)" << "|\n";
    cout << "| " << left << setw(67) << "0. Выход из программы" << "|\n";
    cout << border << "\n";
}

void menuQueue(CompetitionManager& manager) {
    while (true) {
        system("cls");
        manager.displayRegistrationQueue();
        cout << "\n--- УПРАВЛЕНИЕ ОЧЕРЕДЬЮ РЕГИСТРАЦИИ (QUEUE) ---\n";
        cout << "1. Добавить нового участника в конец очереди (push)\n";
        cout << "2. Провести регистрацию первого в очереди (front + pop -> допуск/отказ)\n";
        cout << "3. Редактировать участника по ID\n";
        cout << "4. Удалить участника по ID\n";
        cout << "5. Отсортировать очередь\n";
        cout << "0. Назад в главное меню\n";

        int ch = getSafeInt("Выберите действие: ", 0, 5);
        if (ch == 0) break;
        switch (ch) {
        case 1: manager.addToRegistration(); break;
        case 2: manager.processNextRegistration(); break;
        case 3: manager.editInRegistration(); break;
        case 4: manager.deleteFromRegistration(); break;
        case 5: manager.sortRegistrationQueue(); break;
        }
        waitForKey();
    }
}

void menuPriorityQueue(CompetitionManager& manager) {
    while (true) {
        system("cls");
        manager.displayFinalistsQueue();
        cout << "\n--- УПРАВЛЕНИЕ СТАРТОВЫМ ПРОТОКОЛОМ (PRIORITY_QUEUE) ---\n";
        cout << "1. Добавить участника напрямую в протокол (push)\n";
        cout << "2. Вызвать лидера рейтинга на старт (top + pop)\n";
        cout << "3. Редактировать участника по ID (с пересчётом приоритета)\n";
        cout << "4. Удалить участника по ID\n";
        cout << "0. Назад в главное меню\n";

        int ch = getSafeInt("Выберите действие: ", 0, 4);
        if (ch == 0) break;
        switch (ch) {
        case 1: manager.addToFinalistsDirect(); break;
        case 2: manager.processTopFinalist(); break;
        case 3: manager.editInFinalists(); break;
        case 4: manager.deleteFromFinalists(); break;
        }
        waitForKey();
    }
}

void menuStack(CompetitionManager& manager) {
    while (true) {
        system("cls");
        manager.displayEliminatedStack();
        cout << "\n--- УПРАВЛЕНИЕ ЖУРНАЛОМ ВЫБЫВШИХ (STACK) ---\n";
        cout << "1. Рассмотреть апелляцию последнего выбывшего (top + pop)\n";
        cout << "2. Добавить запись в стек вручную (push)\n";
        cout << "3. Редактировать запись по ID\n";
        cout << "4. Удалить запись по ID\n";
        cout << "5. Отсортировать стек\n";
        cout << "0. Назад в главное меню\n";

        int ch = getSafeInt("Выберите действие: ", 0, 5);
        if (ch == 0) break;
        switch (ch) {
        case 1: manager.processTopAppeal(); break;
        case 2: manager.addToEliminatedDirect(); break;
        case 3: manager.editInEliminated(); break;
        case 4: manager.deleteFromEliminated(); break;
        case 5: manager.sortEliminatedStack(); break;
        }
        waitForKey();
    }
}

void menuSearch(CompetitionManager& manager) {
    while (true) {
        system("cls");
        cout << "\n--- ПОИСК И ФИЛЬТРАЦИЯ ---\n";
        cout << "1. Поиск участника (по ID или ФИО)\n";
        cout << "2. Фильтрация (по виду спорта или рейтингу)\n";
        cout << "0. Назад в главное меню\n";

        int ch = getSafeInt("Выберите действие: ", 0, 2);
        if (ch == 0) break;
        if (ch == 1) manager.searchParticipants();
        else manager.filterParticipants();
        waitForKey();
    }
}

void menuFiles(CompetitionManager& manager) {
    while (true) {
        system("cls");
        cout << "\n--- РАБОТА С ФАЙЛОМ (participants.txt) ---\n";
        cout << "1. Просмотреть содержимое файла participants.txt в консоли\n";
        cout << "2. Принудительно сохранить текущее состояние в файл\n";
        cout << "3. Перезагрузить данные из файла\n";
        cout << "4. Сбросить и пересоздать файл с тестовыми участниками\n";
        cout << "0. Назад в главное меню\n";

        int ch = getSafeInt("Выберите действие: ", 0, 4);
        if (ch == 0) break;
        switch (ch) {
        case 1: manager.viewRawFileInConsole(); break;
        case 2: manager.saveToFile(); cout << "[OK] Данные сохранены.\n"; break;
        case 3: manager.loadFromFile(); cout << "[OK] Данные загружены из файла.\n"; manager.displayAll(); break;
        case 4: manager.initDefaultFile(); cout << "[OK] Файл пересоздан с начальными данными.\n"; manager.displayAll(); break;
        }
        waitForKey();
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    CompetitionManager manager("Открытый кубок БГУИР", "participants.txt");

    while (true) {
        system("cls");
        manager.displayAll();
        printMainMenu();

        int choice = getSafeInt("Выберите пункт меню: ", 0, 6);
        switch (choice) {
        case 1:
            system("cls");
            manager.displayAll();
            waitForKey();
            break;
        case 2:
            menuQueue(manager);
            break;
        case 3:
            menuPriorityQueue(manager);
            break;
        case 4:
            menuStack(manager);
            break;
        case 5:
            menuSearch(manager);
            break;
        case 6:
            menuFiles(manager);
            break;
        case 0:
            cout << "\nЗавершение работы. Данные автоматически сохранены в participants.txt.\n";
            return 0;
        }
    }
}