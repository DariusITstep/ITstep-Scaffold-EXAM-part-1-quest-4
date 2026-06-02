#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "Game.h"

using namespace std;

// LOAD
vector<string> loadWords(const string& path)
{
    ifstream file(path);
    vector<string> words;

    if (!file.is_open())
        return words;

    string line;

    while (getline(file, line))
    {
        if (!line.empty())
            words.push_back(line);
    }

    return words;
}

// MENU
int menu()
{
    int choice;

    while (true)
    {
        system("cls");

        cout << "=====================\n";
        cout << "    HANGMAN GAME\n";
        cout << "=====================\n";
        cout << "1. EASY\n";
        cout << "2. MEDIUM\n";
        cout << "3. HARD\n";
        cout << "0. EXIT\n";
        cout << "=====================\n";
        cout << "Choose: ";

        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input!\n";
            system("pause");
            continue;
        }

        switch (choice)
        {
        case 0:
        case 1:
        case 2:
        case 3:
            return choice;

        default:
            cout << "\nOnly 0-3!\n";
            system("pause");
        }
    }
}

// FILE
string getFile(int level)
{
    if (level == 1) return "words_easy.txt";
    if (level == 2) return "words_medium.txt";
    if (level == 3) return "words_hard.txt";
    return "";
}

// MAIN
int main()
{
    while (true)
    {
        int choice = menu();

        if (choice == 0)
            break;

        string file = getFile(choice);

        vector<string> words = loadWords(file);

        if (words.empty())
        {
            cout << "File error or empty!\n";
            continue;
        }

        Game game(words);
        game.run();
    }

    return 0;
}