# 🧠 Memory Puzzle Game (C++)

## 📌 Project Overview
The **Memory Puzzle Game** is a console-based C++ application that tests a user's memory. The player is shown a sequence of numbers for a limited time and must recall it correctly. As levels increase, the sequence becomes longer and the display time decreases, making the game more challenging.

---

## 🎯 Objectives
- Implement a logic-based interactive game using C++
- Practice concepts like arrays, loops, functions, and file handling
- Improve problem-solving and memory skills

---

## ✨ Features
- 🎮 Menu-driven interface (Start Game, View High Score, Exit)
- 🧠 Increasing difficulty with each level
- ⏱️ Timer-based input (10-second limit)
- 📊 Live score display
- 🏆 High score system (stored in file)
- 📝 Game history tracking (correct vs user input)
- 🔢 Ignores spaces in user input
- ⚡ Dynamic delay system:
  - Level 1–10 → 2 seconds  
  - Level 11–15 → 1.2 seconds  
  - Level 16+ → 1 second  

---

## 🛠️ Technologies Used
- **Language:** C++
- **Libraries:**
  - `<iostream>`
  - `<cstdlib>`
  - `<ctime>`
  - `<thread>`
  - `<chrono>`
  - `<fstream>`

---

## ▶️ How to Run

### 1. Compile
```bash
g++ project.cpp -o project
