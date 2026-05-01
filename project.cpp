#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <fstream>
#include <string>
using namespace std;

// Clear screen
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Simple divider
void line()
{
    cout << "-------------------------------------\n";
}

// Generate sequence
void generateSequence(int arr[], int size)
{
    for(int i = 0; i < size; i++)
        arr[i] = rand() % 10;
}

// Display sequence one-by-one
void displaySequence(int arr[], int size, int level)
{
    clearScreen();
    line();
    cout << "MEMORY PUZZLE GAME\n";
    line();
    cout << "Level: " << level << "\n";
    cout << "Memorize the sequence:\n\n";

    for(int i = 0; i < size; i++)
    {
        cout << arr[i] << " " << flush;
        this_thread::sleep_for(chrono::milliseconds(600));
    }

    this_thread::sleep_for(chrono::seconds(1));
    clearScreen();
}

// Check user input
bool checkSequence(int arr[], int size, string &userInput)
{
    string input, cleaned = "";

    cout << "Enter sequence: ";
    getline(cin >> ws, input);

    auto start = chrono::steady_clock::now();

    for(char c : input)
        if(c != ' ') cleaned += c;

    userInput = cleaned;

    auto end = chrono::steady_clock::now();
    int seconds = chrono::duration_cast<chrono::seconds>(end - start).count();

    if(seconds > 10)
    {
        cout << "Time's up.\n";
        return false;
    }

    if(cleaned.length() != size)
        return false;

    for(int i = 0; i < size; i++)
        if((cleaned[i] - '0') != arr[i])
            return false;

    return true;
}

// Save high score
void saveHighScore(int score)
{
    ofstream file("highscore.txt");
    file << score;
}

// Load high score
int loadHighScore()
{
    ifstream file("highscore.txt");
    int score = 0;
    if(file) file >> score;
    return score;
}

// Menu
void showMenu()
{
    clearScreen();
    line();
    cout << "MEMORY PUZZLE GAME\n";
    line();
    cout << "1. Start Game\n";
    cout << "2. View High Score\n";
    cout << "3. Exit\n";
    line();
    cout << "Enter choice: ";
}

int main()
{
    srand(time(0));
    int choice;

    while(true)
    {
        showMenu();
        cin >> choice;

        if(choice == 1)
        {
            int level = 1;
            int score = 0;
            int sequence[100];

            string history[100];
            int historyCount = 0;

            while(true)
            {
                int size;

                // Pattern-based difficulty
                if(level <= 5)
                    size = 4;
                else
                    size = 5 + (level - 6) / 2;

                generateSequence(sequence, size);
                displaySequence(sequence, size, level);

                string userInput;
                bool result = checkSequence(sequence, size, userInput);

                // Store correct sequence
                string correct = "";
                for(int i = 0; i < size; i++)
                    correct += char(sequence[i] + '0');

                history[historyCount++] =
                    "Level " + to_string(level) +
                    " | Correct: " + correct +
                    " | Your: " + userInput;

                if(result)
                {
                    cout << "Correct.\n";
                    score += level * 10;
                    level++;
                }
                else
                {
                    cout << "\nWrong. Game Over.\n";
                    cout << "Final Score: " << score << endl;

                    int high = loadHighScore();
                    if(score > high)
                    {
                        cout << "New High Score.\n";
                        saveHighScore(score);
                    }

                    cout << "\nGame History:\n";
                    for(int i = 0; i < historyCount; i++)
                        cout << history[i] << endl;

                    cout << "\nPress Enter to continue...";
                    cin.ignore();
                    cin.get();
                    break;
                }

                this_thread::sleep_for(chrono::seconds(1));
            }
        }
        else if(choice == 2)
        {
            clearScreen();
            line();
            cout << "High Score: " << loadHighScore() << endl;
            line();
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
        else if(choice == 3)
        {
            cout << "Exiting...\n";
            break;
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
