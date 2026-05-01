#pragma once
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct ScoreEntry {
    string name;
    int score;
};

class HighScoreManager {
public:
  
    bool updateHighScores(string playerName, int newScore) {
        const int MAX_CAPACITY = 51;
        ScoreEntry entries[MAX_CAPACITY];
        int count = 0;

      
        ifstream readFile("highscores.txt");
        if (readFile.is_open()) {
            while (count < 50 && readFile >> entries[count].name >> entries[count].score) {
                count++;
            }
            readFile.close();
        }

        int previousHighScore = (count > 0) ? entries[0].score : 0;
        bool isNewRecord = (newScore > previousHighScore);

     
        entries[count].name = playerName;
        entries[count].score = newScore;
        count++;

        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (entries[j].score < entries[j + 1].score) {
                    ScoreEntry temp = entries[j];
                    entries[j] = entries[j + 1];
                    entries[j + 1] = temp;
                }
            }
        }

    
        int limit = (count > 50) ? 50 : count;
        ofstream writeFile("highscores.txt");
        if (writeFile.is_open()) {
            for (int i = 0; i < limit; i++) {
                writeFile << entries[i].name << " " << entries[i].score << endl;
            }
            writeFile.close();
        }

        return isNewRecord;
    }

 
    int getScores(ScoreEntry outputArray[], int maxEntries) {
        ifstream readFile("highscores.txt");
        int count = 0;
        if (readFile.is_open()) {
            while (count < maxEntries && readFile >> outputArray[count].name >> outputArray[count].score) {
                count++;
            }
            readFile.close();
        }
        return count;
    }
};