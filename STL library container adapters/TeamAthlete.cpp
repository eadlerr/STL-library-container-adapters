#include "TeamAthlete.h"
#include "Utils.h"
#include <iomanip>

using namespace std;

TeamAthlete::TeamAthlete() : Participant(), teamName("Без команды"), position("Игрок") {}

TeamAthlete::TeamAthlete(int id, const string& fullName, int age, const string& sportType,
    double rating, const string& teamName, const string& position)
    : Participant(id, fullName, age, sportType, rating), teamName(teamName), position(position) {
}

TeamAthlete::~TeamAthlete() {}

string TeamAthlete::getTeamName() const { return teamName; }
string TeamAthlete::getPosition() const { return position; }

void TeamAthlete::inputData() {
    Participant::inputData();
    teamName = getSafeString("Введите название команды: ");
    position = getSafeString("Введите амплуа / позицию: ");
}

void TeamAthlete::editData() {
    cout << "\n--- Редактирование командного игрока [ID: " << id << "] ---\n";
    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Вид спорта (" << sportType << ")\n";
    cout << "4. Рейтинг (" << rating << ")\n";
    cout << "5. Команда (" << teamName << ")\n";
    cout << "6. Позиция (" << position << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 6);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: sportType = getSafeString("Новый вид спорта: "); break;
    case 4: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 5: teamName = getSafeString("Новая команда: "); break;
    case 6: position = getSafeString("Новая позиция: "); break;
    default: break;
    }
}

void TeamAthlete::displayRow() const {
    string extra = teamName + " (" + position + ")";
    cout << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Командный"
        << "| " << left << setw(28) << fullName.substr(0, 27)
        << "| " << right << setw(5) << age
        << " | " << left << setw(18) << sportType.substr(0, 17)
        << "| " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(28) << extra.substr(0, 27) << "\n";
}

string TeamAthlete::getType() const { return "Team"; }

void TeamAthlete::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << teamName << '\n'
        << position << '\n';
}
