#include "CompetitionManager.h"
#include "IndividualAthlete.h"
#include "TeamAthlete.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

CompetitionManager::CompetitionManager(const string& name, const string& filename)
    : tournamentName(name), dataFilename(filename), nextId(1),
    finalistsQueue([](Participant* a, Participant* b) {
    return a->getRating() < b->getRating();
        }) {
    ifstream checkFile(dataFilename);
    if (!checkFile.good()) {
        checkFile.close();
        initDefaultFile();
    }
    else {
        checkFile.close();
        loadFromFile();
    }
}

CompetitionManager::~CompetitionManager() {
    clearAllContainers();
}

void CompetitionManager::clearAllContainers() {
    while (!registrationQueue.empty()) {
        delete registrationQueue.front();
        registrationQueue.pop();
    }
    while (!finalistsQueue.empty()) {
        delete finalistsQueue.top();
        finalistsQueue.pop();
    }
    while (!eliminatedStack.empty()) {
        delete eliminatedStack.top();
        eliminatedStack.pop();
    }
}

void CompetitionManager::printTableHeader(const string& title) const {
    string line(119, '=');
    string subline(119, '-');
    cout << "\n" << line << "\n";

    setConsoleColor(13);
    cout << "  " << title << "\n";
    setConsoleColor(7);

    cout << line << "\n";
    cout << "| " << left << setw(4) << "ID"
        << "| " << left << setw(15) << "Категория"
        << "| " << left << setw(28) << "ФИО спортсмена"
        << "| " << left << setw(5) << "Возр."
        << " | " << left << setw(18) << "Вид спорта"
        << "| " << left << setw(7) << "Рейтинг"
        << " | " << left << setw(28) << "Доп. информация" << "\n";
    cout << subline << "\n";
}

void CompetitionManager::printTableFooter() const {
    cout << string(119, '=') << "\n";
}

void CompetitionManager::displayRegistrationQueue() const {
    printTableHeader("1. ОЧЕРЕДЬ НА РЕГИСТРАЦИЮ И ДОПУСК [QUEUE - FIFO] (Всего: " + to_string(registrationQueue.size()) + ")");
    if (registrationQueue.empty()) {
        cout << "| Очередь пуста.\n";
    }
    else {
        queue<Participant*> temp = registrationQueue;
        while (!temp.empty()) {
            temp.front()->displayRow();
            temp.pop();
        }
    }
    printTableFooter();
}

void CompetitionManager::displayFinalistsQueue() const {
    printTableHeader("2. СТАРТОВЫЙ ПРОТОКОЛ / ЛИДЕРЫ [PRIORITY_QUEUE - ПО РЕЙТИНГУ] (Всего: " + to_string(finalistsQueue.size()) + ")");
    if (finalistsQueue.empty()) {
        cout << "| Стартовый протокол пуст.\n";
    }
    else {
        auto temp = finalistsQueue;
        while (!temp.empty()) {
            temp.top()->displayRow();
            temp.pop();
        }
    }
    printTableFooter();
}

void CompetitionManager::displayEliminatedStack() const {
    printTableHeader("3. ЖУРНАЛ ВЫБЫВШИХ И АПЕЛЛЯЦИЙ [STACK - LIFO, СВЕРХУ ПОСЛЕДНИЙ] (Всего: " + to_string(eliminatedStack.size()) + ")");
    if (eliminatedStack.empty()) {
        cout << "| Журнал выбывших пуст.\n";
    }
    else {
        stack<Participant*> temp = eliminatedStack;
        while (!temp.empty()) {
            temp.top()->displayRow();
            temp.pop();
        }
    }
    printTableFooter();
}

void CompetitionManager::displayAll() const {
    string border(119, '=');
    cout << "\n" << border << "\n";

    setConsoleColor(13);
    cout << "   СОСТОЯНИЕ ТУРНИРА: " << tournamentName << "\n";
    setConsoleColor(7);

    cout << border << "\n";
    displayRegistrationQueue();
    displayFinalistsQueue();
    displayEliminatedStack();
}

Participant* CompetitionManager::createParticipantInteractive() {
    cout << "\nВыберите тип спортсмена:\n";
    cout << "1. Индивидуальный зачёт (указывается разряд)\n";
    cout << "2. Командный зачёт (указывается команда и позиция)\n";
    int type = getSafeInt("Ваш выбор: ", 1, 2);

    Participant* p = nullptr;
    int assignedId = nextId++;
    cout << "Присвоен стартовый ID: " << assignedId << "\n";

    if (type == 1) {
        p = new IndividualAthlete(assignedId, "", 18, "", 10.0, "");
    }
    else {
        p = new TeamAthlete(assignedId, "", 18, "", 10.0, "", "");
    }
    p->inputData();
    return p;
}

void CompetitionManager::addToRegistration() {
    Participant* p = createParticipantInteractive();
    registrationQueue.push(p);
    saveToFile();
    cout << "\n[OK] Участник добавлен в конец очереди на регистрацию. Файл обновлён.\n";
    displayRegistrationQueue();
}

void CompetitionManager::processNextRegistration() {
    if (registrationQueue.empty()) {
        cout << "\nОчередь на регистрацию пуста!\n";
        return;
    }
    Participant* first = registrationQueue.front();
    printTableHeader("СЛЕДУЮЩИЙ УЧАСТНИК НА МАНДАТНОЙ КОМИССИИ:");
    first->displayRow();
    printTableFooter();

    cout << "\nРешение судейской коллегии:\n";
    cout << "1. Допустить к стартам (перевод в Стартовый протокол priority_queue)\n";
    cout << "2. Отказать в допуске (перевод в Журнал выбывших stack)\n";
    cout << "0. Отмена\n";
    int decision = getSafeInt("Выберите действие: ", 0, 2);

    if (decision == 0) return;

    registrationQueue.pop();
    if (decision == 1) {
        finalistsQueue.push(first);
        cout << "\n[OK] Спортсмен допущен и добавлен в стартовый протокол!\n";
    }
    else {
        eliminatedStack.push(first);
        cout << "\n[OK] Спортсмену отказано в допуске. Запись помещена на вершину стека выбывших.\n";
    }
    saveToFile();
    displayAll();
}

void CompetitionManager::editInRegistration() {
    if (registrationQueue.empty()) {
        cout << "\nОчередь на регистрацию пуста!\n";
        return;
    }
    displayRegistrationQueue();
    int targetId = getSafeInt("Введите ID участника для редактирования (0 - отмена): ", 0);
    if (targetId == 0) return;

    bool found = false;
    queue<Participant*> temp;
    while (!registrationQueue.empty()) {
        Participant* p = registrationQueue.front();
        registrationQueue.pop();
        if (p->getId() == targetId) {
            p->editData();
            found = true;
        }
        temp.push(p);
    }
    registrationQueue = temp;

    if (found) {
        saveToFile();
        cout << "\n[OK] Данные обновлены. Файл синхронизирован.\n";
        displayRegistrationQueue();
    }
    else {
        cout << "\n[!] Участник с ID " << targetId << " не найден в очереди.\n";
    }
}

void CompetitionManager::deleteFromRegistration() {
    if (registrationQueue.empty()) {
        cout << "\nОчередь на регистрацию пуста!\n";
        return;
    }
    displayRegistrationQueue();
    int targetId = getSafeInt("Введите ID участника для удаления (0 - отмена): ", 0);
    if (targetId == 0) return;

    bool found = false;
    queue<Participant*> temp;
    while (!registrationQueue.empty()) {
        Participant* p = registrationQueue.front();
        registrationQueue.pop();
        if (p->getId() == targetId) {
            delete p;
            found = true;
        }
        else {
            temp.push(p);
        }
    }
    registrationQueue = temp;

    if (found) {
        saveToFile();
        cout << "\n[OK] Участник с ID " << targetId << " удалён. Файл синхронизирован.\n";
        displayRegistrationQueue();
    }
    else {
        cout << "\n[!] Участник с ID " << targetId << " не найден в очереди.\n";
    }
}

void CompetitionManager::sortRegistrationQueue() {
    if (registrationQueue.size() < 2) {
        cout << "\nНедостаточно элементов для сортировки.\n";
        return;
    }
    cout << "\nКритерий сортировки очереди:\n";
    cout << "1. По ФИО (А -> Я)\n";
    cout << "2. По рейтингу (по убыванию)\n";
    int mode = getSafeInt("Выберите критерий: ", 1, 2);

    vector<Participant*> vec;
    while (!registrationQueue.empty()) {
        vec.push_back(registrationQueue.front());
        registrationQueue.pop();
    }

    if (mode == 1) {
        sort(vec.begin(), vec.end(), [](Participant* a, Participant* b) {
            return a->getFullName() < b->getFullName();
            });
    }
    else {
        sort(vec.begin(), vec.end(), [](Participant* a, Participant* b) {
            return a->getRating() > b->getRating();
            });
    }

    for (Participant* p : vec) {
        registrationQueue.push(p);
    }

    saveToFile();
    cout << "\n[OK] Очередь отсортирована. Файл обновлён.\n";
    displayRegistrationQueue();
}

void CompetitionManager::addToFinalistsDirect() {
    Participant* p = createParticipantInteractive();
    finalistsQueue.push(p);
    saveToFile();
    cout << "\n[OK] Участник добавлен в стартовый протокол согласно рейтингу.\n";
    displayFinalistsQueue();
}

void CompetitionManager::processTopFinalist() {
    if (finalistsQueue.empty()) {
        cout << "\nСтартовый протокол пуст!\n";
        return;
    }
    Participant* leader = finalistsQueue.top();
    printTableHeader("НА СТАРТ ВЫЗЫВАЕТСЯ ЛИДЕР РЕЙТИНГА:");
    leader->displayRow();
    printTableFooter();

    cout << "\nИтог выступления:\n";
    cout << "1. Успешно финишировал (завершить выступление и закрыть протокол)\n";
    cout << "2. Начислить призовые очки рейтинга и вернуть в сетку турнира\n";
    cout << "3. Дисквалификация / сход с дистанции (отправить в стек выбывших)\n";
    cout << "0. Отмена\n";
    int decision = getSafeInt("Выберите действие: ", 0, 3);

    if (decision == 0) return;

    finalistsQueue.pop();
    if (decision == 1) {
        cout << "\n[OK] Спортсмен " << leader->getFullName() << " успешно завершил соревнования!\n";
        delete leader;
    }
    else if (decision == 2) {
        double maxBonus = 100.0 - leader->getRating();
        if (maxBonus <= 0) {
            cout << "\nУ спортсмена уже максимальный рейтинг (100.0)!\n";
            finalistsQueue.push(leader);
        }
        else {
            double bonus = getSafeDouble("Введите количество начисленных баллов (0-" + to_string((int)maxBonus) + "): ", 0.0, maxBonus);
            leader->setRating(leader->getRating() + bonus);
            finalistsQueue.push(leader);
            cout << "\n[OK] Новый рейтинг: " << leader->getRating() << ". Позиция в протоколе пересчитана!\n";
        }
    }
    else {
        eliminatedStack.push(leader);
        cout << "\n[OK] Спортсмен дисквалифицирован и перемещён на вершину стека выбывших.\n";
    }
    saveToFile();
    displayAll();
}
void CompetitionManager::editInFinalists() {
    if (finalistsQueue.empty()) {
        cout << "\nСтартовый протокол пуст!\n";
        return;
    }
    displayFinalistsQueue();
    int targetId = getSafeInt("Введите ID участника для редактирования (0 - отмена): ", 0);
    if (targetId == 0) return;
    bool found = false;
    vector<Participant*> vec;
    while (!finalistsQueue.empty()) {
        Participant* p = finalistsQueue.top();
        finalistsQueue.pop();
        if (p->getId() == targetId) {
            p->editData();
            found = true;
        }
        vec.push_back(p);
    }
    for (Participant* p : vec) {
        finalistsQueue.push(p);
    }
    if (found) {
        saveToFile();
        cout << "\n[OK] Данные обновлены, приоритеты пересчитаны.\n";
        displayFinalistsQueue();
    }
    else {
        cout << "\n[!] Участник с ID " << targetId << " не найден в стартовом протоколе.\n";
    }
}
void CompetitionManager::deleteFromFinalists() {
    if (finalistsQueue.empty()) {
        cout << "\nСтартовый протокол пуст!\n";
        return;
    }
    displayFinalistsQueue();
    int targetId = getSafeInt("Введите ID участника для удаления (0 - отмена): ", 0);
    if (targetId == 0) return;
    bool found = false;
    vector<Participant*> vec;
    while (!finalistsQueue.empty()) {
        Participant* p = finalistsQueue.top();
        finalistsQueue.pop();
        if (p->getId() == targetId) {
            delete p;
            found = true;
        }
        else {
            vec.push_back(p);
        }
    }
    for (Participant* p : vec) {
        finalistsQueue.push(p);
    }
    if (found) {
        saveToFile();
        cout << "\n[OK] Участник с ID " << targetId << " удалён.\n";
        displayFinalistsQueue();
    }
    else {
        cout << "\n[!] Участник с ID " << targetId << " не найден.\n";
    }
}
void CompetitionManager::processTopAppeal() {
    if (eliminatedStack.empty()) {
        cout << "\nЖурнал выбывших пуст!\n";
        return;
    }
    Participant* lastOut = eliminatedStack.top();
    printTableHeader("ПОСЛЕДНИЙ ВЫБЫВШИЙ УЧАСТНИК (ВЕРШИНА СТЕКА):");
    lastOut->displayRow();
    printTableFooter();
    cout << "\nРешение по апелляции:\n";
    cout << "1. Удовлетворить апелляцию (вернуть в Стартовый протокол priority_queue)\n";
    cout << "2. Отклонить апелляцию (окончательно удалить протокол из журнала)\n";
    cout << "0. Отмена\n";
    int decision = getSafeInt("Выберите действие: ", 0, 2);
    if (decision == 0) return;
    eliminatedStack.pop();
    if (decision == 1) {
        finalistsQueue.push(lastOut);
        cout << "\n[OK] Апелляция принята! Спортсмен возвращён в стартовый протокол.\n";
    }
    else {
        cout << "\n[OK] Апелляция отклонена. Протокол закрыт.\n";
        delete lastOut;
    }
    saveToFile();
    displayAll();
}
void CompetitionManager::addToEliminatedDirect() {
    Participant* p = createParticipantInteractive();
    eliminatedStack.push(p);
    saveToFile();
    cout << "\n[OK] Запись добавлена на вершину стека выбывших.\n";
    displayEliminatedStack();
}
void CompetitionManager::editInEliminated() {
    if (eliminatedStack.empty()) {
        cout << "\nЖурнал выбывших пуст!\n";
        return;
    }
    displayEliminatedStack();
    int targetId = getSafeInt("Введите ID участника для редактирования (0 - отмена): ", 0);
    if (targetId == 0) return;
    bool found = false;
    vector<Participant*> vec;
    while (!eliminatedStack.empty()) {
        Participant* p = eliminatedStack.top();
        eliminatedStack.pop();
        if (p->getId() == targetId) {
            p->editData();
            found = true;
        }
        vec.push_back(p);
    }
    for (auto it = vec.rbegin(); it != vec.rend(); ++it) {
        eliminatedStack.push(*it);
    }
    if (found) {
        saveToFile();
        cout << "\n[OK] Запись обновлена.\n";
        displayEliminatedStack();
    }
    else {
        cout << "\n[!] Участник с ID " << targetId << " не найден.\n";
    }
}
void CompetitionManager::deleteFromEliminated() {
    if (eliminatedStack.empty()) {
        cout << "\nЖурнал выбывших пуст!\n";
        return;
    }
    displayEliminatedStack();
    int targetId = getSafeInt("Введите ID участника для удаления (0 - отмена): ", 0);
    if (targetId == 0) return;
    bool found = false;
    vector<Participant*> vec;
    while (!eliminatedStack.empty()) {
        Participant* p = eliminatedStack.top();
        eliminatedStack.pop();
        if (p->getId() == targetId) {
            delete p;
            found = true;
        }
        else {
            vec.push_back(p);
        }
    }
    for (auto it = vec.rbegin(); it != vec.rend(); ++it) {
        eliminatedStack.push(*it);
    }
    if (found) {
        saveToFile();
        cout << "\n[OK] Участник с ID " << targetId << " удалён из журнала.\n";
        displayEliminatedStack();
    }
    else {
        cout << "\n[!] Участник с ID " << targetId << " не найден.\n";
    }
}
void CompetitionManager::sortEliminatedStack() {
    if (eliminatedStack.size() < 2) {
        cout << "\nНедостаточно элементов для сортировки.\n";
        return;
    }
    cout << "\nКритерий сортировки стека:\n";
    cout << "1. По ФИО (А -> Я на вершине)\n";
    cout << "2. По рейтингу (высокий на вершине)\n";
    int mode = getSafeInt("Выберите критерий: ", 1, 2);
    vector<Participant*> vec;
    while (!eliminatedStack.empty()) {
        vec.push_back(eliminatedStack.top());
        eliminatedStack.pop();
    }
    if (mode == 1) {
        sort(vec.begin(), vec.end(), [](Participant* a, Participant* b) {
            return a->getFullName() > b->getFullName();
            });
    }
    else {
        sort(vec.begin(), vec.end(), [](Participant* a, Participant* b) {
            return a->getRating() < b->getRating();
            });
    }
    for (Participant* p : vec) {
        eliminatedStack.push(p);
    }
    saveToFile();
    cout << "\n[OK] Стек отсортирован.\n";
    displayEliminatedStack();
}
void CompetitionManager::searchParticipants() const {
    cout << "\nПоиск по всем контейнерам:\n";
    cout << "1. По стартовому ID\n";
    cout << "2. По части ФИО\n";
    int mode = getSafeInt("Выберите режим поиска: ", 1, 2);
    int searchId = 0;
    string query;
    if (mode == 1) {
        searchId = getSafeInt("Введите ID: ", 1);
    }
    else {
        query = getSafeString("Введите фамилию или имя: ");
    }
    auto matches = [&](Participant* p) {
        if (mode == 1) return p->getId() == searchId;
        return p->getFullName().find(query) != string::npos;
        };
    printTableHeader("РЕЗУЛЬТАТЫ ПОИСКА ПО ВСЕМ ЭТАПАМ ТУРНИРА:");
    int count = 0;
    queue<Participant*> q = registrationQueue;
    while (!q.empty()) {
        if (matches(q.front())) { q.front()->displayRow(); count++; }
        q.pop();
    }
    auto pq = finalistsQueue;
    while (!pq.empty()) {
        if (matches(pq.top())) { pq.top()->displayRow(); count++; }
        pq.pop();
    }
    stack<Participant*> st = eliminatedStack;
    while (!st.empty()) {
        if (matches(st.top())) { st.top()->displayRow(); count++; }
        st.pop();
    }
    if (count == 0) {
        cout << "| Совпадений не найдено.\n";
    }
    printTableFooter();
}
void CompetitionManager::filterParticipants() const {
    cout << "\nФильтрация участников:\n";
    cout << "1. По виду спорта\n";
    cout << "2. По минимальному рейтингу\n";
    int mode = getSafeInt("Выберите критерий фильтрации: ", 1, 2);
    string sport;
    double minRating = 10.0;
    if (mode == 1) {
        sport = getSafeString("Введите вид спорта: ");
    }
    else {
        minRating = getSafeDouble("Введите минимальный рейтинг (10-100): ", 10.0, 100.0);
    }
    auto matches = [&](Participant* p) {
        if (mode == 1) return p->getSportType() == sport;
        return p->getRating() >= minRating;
        };
    printTableHeader("РЕЗУЛЬТАТЫ ФИЛЬТРАЦИИ:");
    int count = 0;
    queue<Participant*> q = registrationQueue;
    while (!q.empty()) {
        if (matches(q.front())) { q.front()->displayRow(); count++; }
        q.pop();
    }
    auto pq = finalistsQueue;
    while (!pq.empty()) {
        if (matches(pq.top())) { pq.top()->displayRow(); count++; }
        pq.pop();
    }
    stack<Participant*> st = eliminatedStack;
    while (!st.empty()) {
        if (matches(st.top())) { st.top()->displayRow(); count++; }
        st.pop();
    }
    if (count == 0) {
        cout << "| Подходящих участников не найдено.\n";
    }
    printTableFooter();
}
void CompetitionManager::initDefaultFile() {
    clearAllContainers();
    nextId = 1;
    registrationQueue.push(new IndividualAthlete(nextId++, "Иванов Алексей Сергеевич", 21, "Лёгкая атлетика", 78.5, "КМС"));
    registrationQueue.push(new TeamAthlete(nextId++, "Смирнов Дмитрий Игоревич", 24, "Баскетбол", 84.0, "Минск-2006", "Разыгрывающий"));
    registrationQueue.push(new IndividualAthlete(nextId++, "Ковалёва Елена Викторовна", 19, "Плавание", 91.2, "МС"));
    finalistsQueue.push(new IndividualAthlete(nextId++, "Петров Максим Андреевич", 22, "Плавание", 95.0, "МСМК"));
    finalistsQueue.push(new TeamAthlete(nextId++, "Волков Артём Олегович", 25, "Футбол", 88.4, "Динамо", "Нападающий"));
    eliminatedStack.push(new IndividualAthlete(nextId++, "Сидоров Павел Николаевич", 20, "Бокс", 65.0, "1-й разряд"));
    saveToFile();
}
void CompetitionManager::saveToFile() const {
    ofstream out(dataFilename);
    if (!out.is_open()) {
        cerr << "Ошибка открытия файла для записи!\n";
        return;
    }
    out << tournamentName << '\n';
    queue<Participant*> qCopy = registrationQueue;
    out << qCopy.size() << '\n';
    while (!qCopy.empty()) {
        qCopy.front()->saveToStream(out);
        qCopy.pop();
    }
    auto pqCopy = finalistsQueue;
    out << pqCopy.size() << '\n';
    while (!pqCopy.empty()) {
        pqCopy.top()->saveToStream(out);
        pqCopy.pop();
    }
    stack<Participant*> sCopy = eliminatedStack;
    vector<Participant*> sVec;
    while (!sCopy.empty()) {
        sVec.push_back(sCopy.top());
        sCopy.pop();
    }
    out << sVec.size() << '\n';
    for (auto it = sVec.rbegin(); it != sVec.rend(); ++it) {
        (*it)->saveToStream(out);
    }
    out.close();
}
Participant* CompetitionManager::loadSingleParticipant(ifstream& in) {
    string type, fullName, sportType;
    int id, age;
    double rating;
    getline(in, type);
    in >> id; in.ignore();
    getline(in, fullName);
    in >> age; in.ignore();
    getline(in, sportType);
    in >> rating; in.ignore();
    if (id >= nextId) {
        nextId = id + 1;
    }
    if (type == "Individual") {
        string rank;
        getline(in, rank);
        return new IndividualAthlete(id, fullName, age, sportType, rating, rank);
    }
    else if (type == "Team") {
        string team, pos;
        getline(in, team);
        getline(in, pos);
        return new TeamAthlete(id, fullName, age, sportType, rating, team, pos);
    }
    return new Participant(id, fullName, age, sportType, rating);
}
void CompetitionManager::loadFromFile() {
    ifstream in(dataFilename);
    if (!in.is_open()) {
        cerr << "Файл не найден!\n";
        return;
    }
    clearAllContainers();
    nextId = 1;
    getline(in, tournamentName);
    int cnt = 0;
    in >> cnt; in.ignore();
    for (int i = 0; i < cnt; ++i) {
        registrationQueue.push(loadSingleParticipant(in));
    }
    in >> cnt; in.ignore();
    for (int i = 0; i < cnt; ++i) {
        finalistsQueue.push(loadSingleParticipant(in));
    }
    in >> cnt; in.ignore();
    for (int i = 0; i < cnt; ++i) {
        eliminatedStack.push(loadSingleParticipant(in));
    }
    in.close();
}
void CompetitionManager::viewRawFileInConsole() const {
    ifstream in(dataFilename);
    if (!in.is_open()) {
        cout << "Файл " << dataFilename << " не найден!\n";
        return;
    }
    cout << "\n================ СОДЕРЖИМОЕ ФАЙЛА (" << dataFilename << ") ================\n";
    string line;
    int lineNum = 1;
    while (getline(in, line)) {
        cout << right << setw(3) << lineNum++ << " | " << line << "\n";
    }
    cout << "=====================================================================\n";
    in.close();
}