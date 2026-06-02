#pragma once
#include <vector>
#include <string>

class Game
{
private:

    std::vector<std::string> words;
    std::string word;
    std::string guessed;

    std::vector<char> history;
    std::vector<char> unique;

    int wrong = 0;
    const int maxWrong = 6;

    std::string decryptCaesar(std::string s);
    std::string getRandomWord();
    void drawHangman(int stage);
    void render();
    bool isValid(char c);        

public:

    Game(const std::vector<std::string>& words);
    void run();

};