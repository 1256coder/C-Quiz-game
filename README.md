# 🎯 C++ Quiz Game

A console-based Quiz Game developed in **C++** that allows users to test their knowledge through interactive quizzes. The game includes **Solo** and **Multiplayer** modes, multiple difficulty levels, randomized questions, score tracking, and file-based question management.

---

## 📌 Features

- 🎮 Solo Mode
- 👥 Multiplayer Mode
- 📚 Three Difficulty Levels
  - Easy
  - Medium
  - Hard
- 🔀 Randomized Questions
- 📂 Questions Loaded from Separate Text Files
- ✅ Input Validation
- 📊 Score Calculation and Results
- 🎨 Colored Console Output (ANSI Colors)
- 🔄 Option to Play Again

---

## 🛠️ Technologies Used

- C++
- Standard Template Library (STL)
- File Handling
- Random Number Generation
- Object-Oriented Programming Concepts

---

## 📁 Project Structure

```
QuizGame/
│
├── main.cpp
├── data/
│   ├── easy.txt
│   ├── medium.txt
│   └── hard.txt
├── README.md
```

---

## 📄 Question File Format

Each line inside the question files should follow this format:

```
Question|Option1|Option2|Option3|Option4|CorrectOption
```

Example:

```
What is 2+2?|3|4|5|6|2
Capital of Pakistan?|Karachi|Lahore|Islamabad|Peshawar|3
```

The last value represents the correct option number (1–4).

---

## ▶️ How to Run

### Compile

```bash
g++ main.cpp -std=c++17 -o QuizGame
```

### Run

Windows

```bash
QuizGame.exe
```

Linux/macOS

```bash
./QuizGame
```

---

## 🎮 Gameplay

### Solo Mode

- Select a difficulty level.
- Five random questions are loaded from the corresponding text file.
- Earn one point for each correct answer.
- View your final score after completing the quiz.

### Multiplayer Mode

- Player 1 enters custom questions for Player 2.
- Player 2 answers the questions.
- Players switch roles.
- The player with the highest score wins.

---

## 📚 Concepts Used

- Functions
- Structures
- Arrays
- Vectors
- File Handling
- Randomization
- Input Validation
- Modular Programming

---

## 🚀 Future Improvements

- Timer for each question
- High score leaderboard
- Login system
- Categories (Science, Sports, Programming, etc.)
- GUI version using Qt or SFML
- Save scores to a file
- More question packs

---

## 👨‍💻 Author
Taha Ali

Developed as a C++ programming project to demonstrate file handling, randomization, modular programming, and console application development.

---

## 📜 License

This project is created for educational purposes and is free to use and modify.
