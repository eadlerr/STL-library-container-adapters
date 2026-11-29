#include "IndividualAthlete.h"
#include "Utils.h"
#include <iomanip>

using namespace std;

IndividualAthlete::IndividualAthlete() : Participant(), sportsRank("Без разряда") {}

IndividualAthlete::IndividualAthlete(int id, const string& fullName, int age, const string& sportType,
    double rating, const string& sportsRank)
    : Participant(id, fullName, age, sportType, rating), sportsRank(sportsRank) {
}

IndividualAthlete::~IndividualAthlete() {}

string IndividualAthlete::getSportsRank() const { return sportsRank; }
void IndividualAthlete::setSportsRank(const string& rank) { sportsRank = rank; }

void IndividualAthlete::inputData() {
    Participant::inputData();
    sportsRank = getSafeString("Введите спортивный разряд/звание (напр. КМС, МС, 1-й): ");
}

void IndividualAthlete::editData() {
    cout << "\n--- Редактирование индивидуального спортсмена [ID: " << id << "] ---\n";
    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Вид спорта (" << sportType << ")\n";
    cout << "4. Рейтинг (" << rating << ")\n";
    cout << "5. Разряд (" << sportsRank << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 5);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: sportType = getSafeString("Новый вид спорта: "); break;
    case 4: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 5: sportsRank = getSafeString("Новый разряд: "); break;
    default: break;
    }
}

void IndividualAthlete::displayRow() const {
    string extra = "Разряд: " + sportsRank;
    cout << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Индивидуальный"
        << "| " << left << setw(28) << fullName.substr(0, 27)
        << "| " << right << setw(5) << age
        << " | " << left << setw(18) << sportType.substr(0, 17)
        << "| " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(28) << extra.substr(0, 27) << "\n";
}

string IndividualAthlete::getType() const { return "Individual"; }

void IndividualAthlete::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << sportsRank << '\n';
}
