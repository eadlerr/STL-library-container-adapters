#pragma once

#include "Participant.h"
#include <queue>
#include <stack>
#include <vector>
#include <functional>
#include <string>

class CompetitionManager {
private:
    std::string tournamentName;
    std::string dataFilename;
    int nextId;

    std::queue<Participant*> registrationQueue;

    std::priority_queue<Participant*, std::vector<Participant*>,
        std::function<bool(Participant*, Participant*)>> finalistsQueue;

    std::stack<Participant*> eliminatedStack;

    void printTableHeader(const std::string& title) const;
    void printTableFooter() const;
    Participant* createParticipantInteractive();
    Participant* loadSingleParticipant(std::ifstream& in);
    void clearAllContainers();

public:
    CompetitionManager(const std::string& name, const std::string& filename);
    ~CompetitionManager();

    void displayRegistrationQueue() const;
    void displayFinalistsQueue() const;
    void displayEliminatedStack() const;
    void displayAll() const;

    void addToRegistration();
    void processNextRegistration();
    void editInRegistration();
    void deleteFromRegistration();
    void sortRegistrationQueue();

    void addToFinalistsDirect();
    void processTopFinalist();
    void editInFinalists();
    void deleteFromFinalists();

    void processTopAppeal();
    void addToEliminatedDirect();
    void editInEliminated();
    void deleteFromEliminated();
    void sortEliminatedStack();

    void searchParticipants() const;
    void filterParticipants() const;

    void initDefaultFile();
    void saveToFile() const;
    void loadFromFile();
    void viewRawFileInConsole() const;
};


