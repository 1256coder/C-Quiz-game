#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <limits>

// ---------- Cross-platform clear screen ----------
// NOTE: <windows.h> must be included BEFORE "using namespace std;" below.
// Windows' RPC headers (rpcndr.h, oaidl.h, etc.) declare a global
// "typedef unsigned char byte;". If "using namespace std;" runs first,
// std::byte (from <cstddef>, C++17) becomes visible unqualified too, and
// the compiler can no longer tell which "byte" the Windows headers mean —
// producing a flood of "reference to 'byte' is ambiguous" errors.
#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    void clearScreen() { system("cls"); }

    // Windows consoles don't interpret ANSI color codes by default; this
    // turns that support on so escape sequences render as colors instead
    // of printing as raw text/garbled symbols.
    void enableAnsiSupport() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut == INVALID_HANDLE_VALUE) return;
        DWORD mode = 0;
        if (!GetConsoleMode(hOut, &mode)) return;
        mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, mode);
    }
#else
    void clearScreen() { system("clear"); }
    void enableAnsiSupport() {} // no-op on non-Windows terminals
#endif

using namespace std;

// Colors
namespace col {
    const string RESET  = "\033[0m";
    const string RED    = "\033[31m";
    const string GREEN  = "\033[32m";
    const string YELLOW = "\033[33m";
    const string BLUE   = "\033[34m";
    const string PURPLE = "\033[35m";
    const string CYAN   = "\033[36m";
}

// ---------- Question data ----------
struct Question {
    string text;
    array<string, 4> options;
    int correctOption; // 1-4
};

string playerName;

// Parses one "|"-delimited line into a Question. Returns false if malformed.
bool parseQuestionLine(const string& line, Question& outQ) {
    vector<string> fields;
    stringstream ss(line);
    string field;
    while (getline(ss, field, '|')) fields.push_back(field);
    if (fields.size() != 6) return false;

    outQ.text = fields[0];
    outQ.options = { fields[1], fields[2], fields[3], fields[4] };
    try {
        outQ.correctOption = stoi(fields[5]);
    } catch (...) {
        return false;
    }
    return outQ.correctOption >= 1 && outQ.correctOption <= 4;
}

// Loads all valid questions from a file. Malformed/blank/comment lines are skipped.
vector<Question> loadQuestions(const string& path) {
    vector<Question> questions;
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open question file: " << path << "\n";
        return questions;
    }

    string line;
    int lineNumber = 0;
    while (getline(file, line)) {
        lineNumber++;
        if (line.empty() || line[0] == '#') continue;
        Question q;
        if (parseQuestionLine(line, q)) {
            questions.push_back(q);
        } else {
            cerr << "Skipping malformed question at " << path << " line " << lineNumber << "\n";
        }
    }
    return questions;
}

// Returns up to `count` random, non-repeating questions from the pool.
vector<Question> pickRandomQuestions(vector<Question> pool, int count) {
    static random_device rd;
    static mt19937 rng(rd());
    shuffle(pool.begin(), pool.end(), rng);
    if (count < static_cast<int>(pool.size())) pool.resize(count);
    return pool;
}

// ---------- Input helpers ----------
char readYesNo(const string& prompt) {
    char c;
    while (true) {
        cout << col::YELLOW << prompt << col::RESET;
        cin >> c;
        c = tolower(c);
        if (c == 'y' || c == 'n') return c;
        cout << col::RED << "Invalid input, please enter y or n.\n" << col::RESET;
    }
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) return value;
        cout << col::RED << "Invalid input, please enter a number between "
             << minVal << " and " << maxVal << ".\n" << col::RESET;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ---------- Forward declarations ----------
void startGame();
void endGame();
void intro();
void soloOrMultiplayer();
void printRules();
void soloChoice();
void runSoloQuiz(const string& difficultyName, const string& file, int questionCount);
void multiplayerMode();
void continueGame();

// ---------- Game flow ----------
void startGame() {
    cout << "\n\n\t\t--------------------------------------------\n";
    cout << col::GREEN << "\t\t           Welcome to the Game!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    char start = readYesNo("\n\t\tDo you want to start the game? (y/n): ");
    if (start == 'y') intro();
    else endGame();
}

void endGame() {
    clearScreen();
    cout << "\t\t----------------------------------------------------\n";
    cout << col::RED << "\n\t\t                        End!\n" << col::RESET;
    cout << "\n\t\t----------------------------------------------------\n";
    cout << col::BLUE << "\n\t\tThanks for playing the game. Goodbye, have a great day!" << col::RESET;
    cout << "\n\n\t\t----------------------------------------------------\n";
}

void intro() {
    clearScreen();
    cout << "\t\t--------------------------------------------\n";
    cout << col::CYAN << "\t\t           INTRODUCTION!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    cout << col::YELLOW << "\n\t\tEnter your name: " << col::RESET;
    cin.ignore();
    getline(cin, playerName);
    if (playerName.empty()) playerName = "Player";

    cout << col::YELLOW << "\n\t\tHello " << playerName
         << ", I hope you will enjoy the game!\n" << col::RESET;

    char played = readYesNo("\n\t\tHave you played this game before? (y/n): ");
    clearScreen();
    if (played == 'n') printRules();
    soloOrMultiplayer();
}

void printRules() {
    cout << "\t\t--------------------------------------------\n";
    cout << col::RED << "\t\t             RULES!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    cout << col::YELLOW
         << "\n\t\tSOME RULES OF THE GAME:\n"
         << "\n\t\t- In Solo mode you choose a difficulty and answer 5 questions.\n"
         << "\n\t\t- In Multiplayer mode, one player asks questions and the other answers,\n"
         << "\t\t  then you switch roles.\n"
         << "\n\t\t- One point is awarded per correct answer in both modes.\n"
         << col::RESET << endl;
}

void soloOrMultiplayer() {
    cout << "\n\t\t--------------------------------------------\n";
    cout << col::CYAN << "\t\t              Mode!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    cout << col::YELLOW << "\n\t\t1: Solo\n\t\t2: Multiplayer\n" << col::RESET;
    int choice = readIntInRange("\n\t\tChoice: ", 1, 2);
    if (choice == 1) soloChoice();
    else multiplayerMode();
}

void soloChoice() {
    clearScreen();
    cout << "\t\t--------------------------------------------\n";
    cout << col::CYAN << "\t\t             DIFFICULTY!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    cout << col::GREEN << "\n\t\t1. Easy" << col::RESET;
    cout << col::YELLOW << "\n\t\t2. Medium" << col::RESET;
    cout << col::RED << "\n\t\t3. Hard" << col::RESET << "\n";
    int difficulty = readIntInRange("\n\t\tChoice: ", 1, 3);

    const int QUESTIONS_PER_ROUND = 5;
    switch (difficulty) {
        case 1: runSoloQuiz("Easy", "data/easy.txt", QUESTIONS_PER_ROUND); break;
        case 2: runSoloQuiz("Medium", "data/medium.txt", QUESTIONS_PER_ROUND); break;
        case 3: runSoloQuiz("Hard", "data/hard.txt", QUESTIONS_PER_ROUND); break;
    }
}

void runSoloQuiz(const string& difficultyName, const string& file, int questionCount) {
    vector<Question> pool = loadQuestions(file);
    if (pool.empty()) {
        cout << col::RED << "\nCould not load questions from " << file
             << ". Returning to menu.\n" << col::RESET;
        soloOrMultiplayer();
        return;
    }
    vector<Question> round = pickRandomQuestions(pool, questionCount);

    clearScreen();
    cout << "\t\t--------------------------------------------\n";
    cout << col::RED << "\t\t                QUESTIONS!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    cout << col::PURPLE << "\nDifficulty level is set to " << difficultyName << col::RESET << "\n";

    int correctCount = 0;
    for (size_t i = 0; i < round.size(); i++) {
        const Question& q = round[i];
        cout << col::CYAN << "\nQuestion " << (i + 1) << ": " << q.text << "\n" << col::RESET;
        cout << col::YELLOW;
        for (int o = 0; o < 4; o++) cout << (o + 1) << ". " << q.options[o] << "\n";
        cout << col::RESET;

        int userAnswer = readIntInRange("Choose your answer (1-4): ", 1, 4);
        if (userAnswer == q.correctOption) {
            cout << col::GREEN << "Correct!\n" << col::RESET;
            correctCount++;
        } else {
            cout << col::RED << "Incorrect!\n" << col::RESET;
            cout << col::YELLOW << "The correct answer was: " << q.correctOption
                 << ". " << q.options[q.correctOption - 1] << col::RESET << "\n";
        }
    }

    int total = static_cast<int>(round.size());
    int incorrect = total - correctCount;

    clearScreen();
    cout << "\n\t\t-----------------------------------------\n";
    cout << col::BLUE << "\t\t            Quiz Results\n" << col::RESET;
    cout << "\t\t-----------------------------------------\n";
    cout << "\t\tPlayer: " << playerName << "\n";
    cout << col::GREEN << "\t\tCorrect Answers: " << correctCount << col::RESET << "\n";
    cout << col::RED << "\t\tIncorrect Answers: " << incorrect << col::RESET << "\n";
    cout << "\t\tTotal Questions: " << total << "\n";
    cout << "\t\t-----------------------------------------\n";

    if (correctCount == total) {
        cout << col::GREEN << "\n\t\tPerfect score! Excellent work!\n" << col::RESET;
    } else if (correctCount >= total / 2) {
        cout << col::CYAN << "\n\t\tGreat job! You're almost there!\n" << col::RESET;
    } else {
        cout << col::YELLOW << "\n\t\tGood effort! Try again for a higher score.\n" << col::RESET;
    }
    cout << "\t\t-----------------------------------------\n";

    continueGame();
}

Question readQuestionFromPlayer(int questionNumber) {
    Question q;
    cout << col::BLUE << "Enter question " << questionNumber << ":\n" << col::RESET;
    cout << col::YELLOW << "Question: " << col::RESET;
    getline(cin, q.text);

    for (int o = 0; o < 4; o++) {
        cout << col::CYAN << "Option " << (o + 1) << ": " << col::RESET;
        getline(cin, q.options[o]);
    }

    q.correctOption = readIntInRange("Enter the correct option (1-4): ", 1, 4);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return q;
}

void runMultiplayerRound(const vector<Question>& questions, const string& answererName, int& answererScore) {
    for (size_t i = 0; i < questions.size(); i++) {
        const Question& q = questions[i];
        cout << col::PURPLE << "\n\t\t--- " << answererName << "'s turn to answer ---\n" << col::RESET;
        cout << col::CYAN << "\nQuestion: " << q.text << "\n" << col::RESET;
        cout << col::YELLOW;
        for (int o = 0; o < 4; o++) cout << "Option " << (o + 1) << ": " << q.options[o] << "\n";
        cout << col::RESET;

        int userAnswer = readIntInRange("Choose your answer (1-4): ", 1, 4);
        if (userAnswer == q.correctOption) {
            cout << col::GREEN << "Correct!\n" << col::RESET;
            answererScore++;
        } else {
            cout << col::RED << "Incorrect! The correct answer was " << q.correctOption
                 << ". " << q.options[q.correctOption - 1] << "\n" << col::RESET;
        }
    }
}

void multiplayerMode() {
    clearScreen();
    cout << "\t\t--------------------------------------------\n";
    cout << col::RED << "\t\t            MULTIPLAYER MODE!\n" << col::RESET;
    cout << "\t\t--------------------------------------------\n";
    int questionCount = readIntInRange("How many questions do you want to ask each other? (1-20): ", 1, 20);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << col::PURPLE << "\nPlayer 1, write " << questionCount << " questions for Player 2.\n" << col::RESET;
    vector<Question> setByPlayer1;
    for (int i = 0; i < questionCount; i++) setByPlayer1.push_back(readQuestionFromPlayer(i + 1));

    clearScreen();
    int player2Score = 0;
    runMultiplayerRound(setByPlayer1, "Player 2", player2Score);

    clearScreen();
    cout << col::PURPLE << "\nPlayer 2, write " << questionCount << " questions for Player 1.\n" << col::RESET;
    vector<Question> setByPlayer2;
    for (int i = 0; i < questionCount; i++) setByPlayer2.push_back(readQuestionFromPlayer(i + 1));

    clearScreen();
    int player1Score = 0;
    runMultiplayerRound(setByPlayer2, "Player 1", player1Score);

    clearScreen();
    cout << "\t\t-----------------------------------------\n";
    cout << col::BLUE << "\t\t            Quiz Results\n" << col::RESET;
    cout << "\t\t-----------------------------------------\n";
    cout << "\t\tQuestions per player: " << questionCount << "\n";
    cout << col::GREEN << "\t\tPLAYER 1 SCORE: " << player1Score << "\n";
    cout << "\t\tPLAYER 2 SCORE: " << player2Score << col::RESET << "\n";
    cout << "\t\t-----------------------------------------\n";

    if (player2Score > player1Score) {
        cout << col::GREEN << "\t\tPLAYER 2 WINS!\n" << col::RESET;
        cout << col::YELLOW << "\t\tPlayer 1, better luck next time.\n" << col::RESET;
    } else if (player1Score > player2Score) {
        cout << col::GREEN << "\t\tPLAYER 1 WINS!\n" << col::RESET;
        cout << col::YELLOW << "\t\tPlayer 2, better luck next time.\n" << col::RESET;
    } else {
        cout << col::PURPLE << "\t\tIT'S A TIE!\n" << col::RESET;
    }
    cout << "\t\t-----------------------------------------\n";

    continueGame();
}

void continueGame() {
    cout << "\n\t\t-----------------------------------------\n";
    cout << col::BLUE << "\t\t            CONTINUE\n" << col::RESET;
    cout << "\t\t-----------------------------------------\n";
    char again = readYesNo("\t\tDo you want to continue playing? (y/n): ");
    if (again == 'y') {
        clearScreen();
        soloOrMultiplayer();
    } else {
        endGame();
    }
}

int main() {
    enableAnsiSupport();
    startGame();
    return 0;
}