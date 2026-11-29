#pragma once

#include "Participant.h"

class IndividualAthlete : public Participant {
private:
    std::string sportsRank;

public:
    IndividualAthlete();
    IndividualAthlete(int id, const std::string& fullName, int age, const std::string& sportType,
        double rating, const std::string& sportsRank);
    ~IndividualAthlete() override;

    std::string getSportsRank() const;
    void setSportsRank(const std::string& rank);

    void inputData() override;
    void editData() override;
    void displayRow() const override;
    std::string getType() const override;
    void saveToStream(std::ofstream& out) const override;
};


