#pragma once

#include "Participant.h"

class TeamAthlete : public Participant {
private:
    std::string teamName;
    std::string position;

public:
    TeamAthlete();
    TeamAthlete(int id, const std::string& fullName, int age, const std::string& sportType,
        double rating, const std::string& teamName, const std::string& position);
    ~TeamAthlete() override;

    std::string getTeamName() const;
    std::string getPosition() const;

    void inputData() override;
    void editData() override;
    void displayRow() const override;
    std::string getType() const override;
    void saveToStream(std::ofstream& out) const override;
};

