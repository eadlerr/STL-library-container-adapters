#include "Participant.h"
#include "Utils.h"
#include <iomanip>

using namespace std;

Participant::Participant() : id(0), fullName("Неизвестно"), age(18), sportType("Общий"), rating(10.0) {}

Participant::Participant(int id, const string& fullName, int age, const string& sportType, double rating)
    : id(id), fullName(fullName), age(age), sportType(sportType), rating(rating) {
}

Participant::Participant(const Participant& other)
    : id(other.id), fullName(other.fullName), age(other.age), sportType(other.sportType), rating(other.rating) {
}

Participant::~Participant() {}

int Participant::getId() const { return id; }
string Participant::getFullName() const { return fullName; }
int Participant::getAge() const { return age; }
string Participant::getSportType() const { return sportType; }
double Participant::getRating() const { return rating; }

void Participant::setFullName(const string& fullName) { this->fullName = fullName; }
void Participant::setAge(int age) { if (age > 0) this->age = age; }
void Participant::setSportType(const string& sportType) { this->sportType = sportType; }
void Participant::setRating(double rating) { if (rating >= 10.0 && rating <= 100.0) this->rating = rating; }

void Participant::inputData() {
    fullName = getSafeString("Введите ФИО спортсмена: ");
    age = getSafeInt("Введите возраст: ", 10, 100);
    sportType = getSafeString("Введите вид спорта: ");
    rating = getSafeDouble("Введите стартовый рейтинг (10-100): ", 10.0, 100.0);
}

void Participant::editData() {
    cout << "\n--- Редактирование участника [ID: " << id << "] ---\n";
    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Вид спорта (" << sportType << ")\n";
    cout << "4. Рейтинг (" << rating << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 4);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: sportType = getSafeString("Новый вид спорта: "); break;
    case 4: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    default: break;
    }
}

void Participant::displayRow() const {
    cout << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Базовый"
        << "| " << left << setw(28) << fullName.substr(0, 27)
        << "| " << right << setw(5) << age
        << " | " << left << setw(18) << sportType.substr(0, 17)
        << "| " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(28) << "-" << "\n";
}

string Participant::getType() const { return "Base"; }

void Participant::saveToStream(ofstream& out) const {
    out << getType() << '\n'
        << id << '\n'
        << fullName << '\n'
        << age << '\n'
        << sportType << '\n'
        << rating << '\n';
}
