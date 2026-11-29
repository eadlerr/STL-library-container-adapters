#pragma once

#include <iostream>
#include <fstream>
#include <string>

class Participant {
protected:
    int id;
    std::string fullName;
    int age;
    std::string sportType;
    double rating;

public:
    Participant();
    Participant(int id, const std::string& fullName, int age, const std::string& sportType, double rating);
    Participant(const Participant& other);
    virtual ~Participant();

    int getId() const;
    std::string getFullName() const;
    int getAge() const;
    std::string getSportType() const;
    double getRating() const;

    void setFullName(const std::string& fullName);
    void setAge(int age);
    void setSportType(const std::string& sportType);
    void setRating(double rating);

    virtual void inputData();
    virtual void editData();
    virtual void displayRow() const;
    virtual std::string getType() const;
    virtual void saveToStream(std::ofstream& out) const;
};


