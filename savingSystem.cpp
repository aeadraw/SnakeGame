#include "savingSystem.h"

void SavingSystem::Load(int &obj) {
    std::ifstream inputFile("highscore.txt");

    if (inputFile.is_open()) {

        inputFile >> obj;

        inputFile.close();
    }
}

void SavingSystem::save(int &obj) {
    std::ofstream outputFile("highscore.txt");

    if (outputFile.is_open()) {

        outputFile << obj ;

        outputFile.close();
    }
}