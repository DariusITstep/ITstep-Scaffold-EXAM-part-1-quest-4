#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cctype>

using namespace std;

// INIT
Game::Game(const vector<string>& w) : words(w)
{
    srand((unsigned)time(0));

    word = decryptCaesar(getRandomWord());
    guessed = string(word.size(), '_');
}

// VALID
bool Game::isValid(char c)
{
    return c >= 'A' && c <= 'Z';
}

// CAESAR
string Game::decryptCaesar(string s)
{
    for (char& c : s)
        if (c >= 'A' && c <= 'Z')
            c = char((c - 'A' - 5 + 26) % 26 + 'A');

    return s;
}

// RANDOM
string Game::getRandomWord()
{
    return words[rand() % words.size()];
}

// HANGMAN
void Game::drawHangman(int stage)
{
    const string g[7] = {
R"(
   +---+
   |   |
       |
       |
       |
       |
=========
)",
R"(
   +---+
   |   |
   O   |
       |
       |
       |
=========
)",
R"(
   +---+
   |   |
   O   |
   |   |
       |
       |
=========
)",
R"(
   +---+
   |   |
   O   |
  /|   |
       |
       |
=========
)",
R"(
   +---+
   |   |
   O   |
  /|\  |
       |
       |
=========
)",
R"(
   +---+
   |   |
   O   |
  /|\  |
  /    |
       |
=========
)",
R"(
   +---+
   |   |
   O   |
  /|\  |
  / \  |
       |
=========
)"
    };

    cout << g[stage];
}

// RENDER
void Game::render()
{
    system("cls");

    drawHangman(wrong);

    cout << "\n\n WORD: ";
    for (char c : guessed) cout << c << " ";

    cout << "\n\n ERRORS: " << wrong;
    cout << "\n MAX: " << maxWrong;

    cout << "\n\n UNIQUE: ";
    for (char c : unique) cout << c << " ";

    cout << "\n HISTORY: ";
    for (char c : history) cout << c << " ";

    cout << "\n";
}

// GAME LOOP
void Game::run()
{
    if (word.empty()) return;

    time_t start = time(nullptr);

    while (wrong < maxWrong && guessed != word)
    {
        render();

        cout << "\n Enter letter (0 = exit): ";

        char input;
        cin >> input;

        if (input == '0')
            break;

        char c = toupper(input);

        if (!isValid(c))
            continue;

        history.push_back(c);

        if (find(unique.begin(), unique.end(), c) == unique.end())
            unique.push_back(c);

        bool ok = false;

        for (int i = 0; i < word.size(); i++)
        {
            if (word[i] == c)
            {
                guessed[i] = c;
                ok = true;
            }
        }

        if (!ok)
            wrong++;
    }

    time_t end = time(nullptr);

    render();
    
    cout << "\n\n=====================";
    cout << "\n GAME OVER";
    cout << "\n WORD: " << word;
    cout << "\n TIME: " << (int)difftime(end, start) << " sec";
    cout << "\n HISTORY SIZE: " << history.size();
    cout << "\n=====================\n";
    
}