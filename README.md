## 🎮 2D Tetris Game with Dual-Clear Mechanism using OpenGL

A modern implementation of the classic Tetris game developed using OpenGL and GLUT in C++, featuring a unique **Dual-Clear System** that combines traditional row clearing with color-based matching mechanics.

---

## <img width="19" height="19" alt="image" src="https://github.com/user-attachments/assets/0ce9f1d6-55a3-4fcb-845b-f044227c07c3" /> American International University-Bangladesh (AIUB)

**Department:** Computer Science

**Course:** 00504 – Computer Graphics

**Semester:** Spring 2025-2026

**Section:** L

**Group:** 6

### Supervised By:

**Rahnuma Tasmin**

Assistant Professor

Department of Computer Science

American International University-Bangladesh (AIUB)

---

## Developed By:

### Farnaz Faria

### Jannatul Masiyat

### Tashfique Mahbub Jaami

### Shahir Ahmed


---

# 🖼️ Overview

This project presents a customized version of the classic Tetris game developed using OpenGL and GLUT in C++.

Players control falling tetromino blocks and strategically place them on a grid to clear rows and earn points. Alongside traditional row-clearing mechanics, the game introduces an innovative feature called the **Dual-Clear Mechanism**, where six or more consecutive blocks of the same color are automatically removed either horizontally or vertically.

The project demonstrates concepts of computer graphics, animation, collision detection, user interaction, and real-time game logic.

---

# 🎯 Project Objectives

* Develop a complete 2D game using OpenGL and GLUT
* Implement traditional Tetris gameplay mechanics
* Design an advanced Dual-Clear System
* Create smooth real-time animations
* Implement collision detection and piece placement logic
* Develop an interactive graphical user interface
* Apply computer graphics concepts in game development

---

# 🛠️ Tools & Technologies

| Component            | Description              |
| -------------------- | ------------------------ |
| 💻 Language          | C++                      |
| 🧩 Graphics Library  | OpenGL                   |
| 🪟 Window Management | GLUT                     |
| 🏗️ IDE               | Code::Blocks             |
| 🎨 Graphics Type     | 2D Rendering             |
| ⚙️ Libraries         | Standard C/C++ Libraries |

---

# ✨ Features

* 🎮 Classic Tetris Gameplay
* 🧩 Multiple Tetromino Shapes
* 🌈 Dual-Clear System (Unique Feature)
* 🏆 Real-Time Score Tracking
* 📈 Dynamic Level Progression
* ⚡ Increasing Difficulty
* ✨ Flash Animation Before Clearing
* ⌨️ Responsive Keyboard Controls
* 🔄 Restart Functionality
* 🖥️ User-Friendly Interface Panels
* 🎯 Collision Detection System
* ⏰ Timer-Based Continuous Gameplay

---

# 🔥 Unique Feature: Dual-Clear System

Unlike traditional Tetris games, this project supports two clearing mechanisms:

### 🧱 Standard Row Clear

A row is removed when all cells are filled.

### 🌈 Color Match Clear

Six or more consecutive blocks of the same color are automatically cleared horizontally or vertically.

This feature introduces additional strategy and makes gameplay more engaging and challenging.

---

# 🧩 Core Functions

| Function               | Description                         |
| ---------------------- | ----------------------------------- |
| `drawCell()`           | Draws individual blocks             |
| `drawGrid()`           | Renders the game grid               |
| `drawBoard()`          | Displays placed blocks              |
| `drawActivePiece()`    | Draws the current falling tetromino |
| `spawnPiece()`         | Generates new pieces                |
| `canPlace()`           | Checks valid placement positions    |
| `lockPiece()`          | Locks pieces onto the board         |
| `markFullRows()`       | Detects completed rows              |
| `markColorMatch6()`    | Detects color matches of 6+ blocks  |
| `runClearChecks()`     | Executes clearing logic             |
| `applyClears()`        | Removes flagged blocks              |
| `stepClearAnimation()` | Handles flashing animation          |
| `drawScorePanel()`     | Displays score and level            |
| `drawControlsPanel()`  | Shows game controls                 |
| `drawInfoStrip()`      | Displays game messages              |
| `handleKeypress()`     | Processes keyboard input            |
| `update()`             | Controls game flow and timing       |
| `display()`            | Main rendering function             |

---

# 🎮 Controls

| Key   | Action       |
| ----- | ------------ |
| A / a | Move Left    |
| D / d | Move Right   |
| S / s | Soft Drop    |
| W / w | Rotate Piece |
| Space | Rotate Piece |
| R / r | Restart Game |

---

# 🎓 Learning Outcomes

## 💼 Industry Skills

* OpenGL Graphics Programming
* Real-Time Game Development
* Event-Driven Programming
* Collision Detection Techniques
* Interactive User Interface Design
* Modular Programming Practices

## 📚 Academic Benefits

* Understanding Computer Graphics Fundamentals
* Application of Rendering Techniques
* Game Logic Implementation
* Animation and Timer-Based Systems
* Grid-Based System Design
* Advanced Problem Solving

---

# 📷 Screenshots

## 🎮 Main Gameplay Screen


<img width="491" height="528" alt="image" src="https://github.com/user-attachments/assets/c8e24604-a30b-4063-8427-373fbd941439" />


## 🏆 Score & Level System


<img width="438" height="606" alt="image" src="https://github.com/user-attachments/assets/a41b8a18-e433-4f31-b0c0-7197ed7dbec5" />

## 💀 Game Over Screen

<img width="467" height="602" alt="image" src="https://github.com/user-attachments/assets/b8147945-d4cb-4f6e-9e9c-65a96f07f491" />


---

# 🚀 How to Run

### Clone the Repository

```bash
git clone https://github.com/JannatulMasiyat19/Computer-Graphics-Project.git
```

### Open the Project

Open the project in **Code::Blocks** or your preferred C++ IDE.

### Configure Libraries

Make sure the following libraries are properly installed and configured:

* OpenGL
* GLUT / FreeGLUT

### Build and Run

Compile the project and execute the program.

### Start Playing 🎮

Use the keyboard controls to move, rotate, and place tetromino pieces while maximizing your score through row clears and color-match clears.

---

# 🧠 Concept Summary

This project enhances the classic Tetris experience by introducing a Dual-Clear Mechanism that rewards players for both efficient row completion and strategic color matching.

The combination of OpenGL graphics rendering, real-time interaction, animation effects, and custom game logic demonstrates how computer graphics concepts can be applied to create engaging interactive games.

> "Classic gameplay meets creative innovation through graphics and game logic."

---

# 🔮 Future Improvements

* 🔊 Sound Effects and Background Music
* ⏸️ Pause Functionality
* 👀 Next Piece Preview
* 📦 Hold Piece System
* 🏅 High Score Tracking
* 🎨 Enhanced Graphics and Visual Effects
* 🌐 Multiplayer Support

---



