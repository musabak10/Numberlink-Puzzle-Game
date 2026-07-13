# Numberlink Puzzle Game

A Numberlink Puzzle Game developed in C that allows players to solve randomly generated or file-based puzzles in both manual and automatic modes. The project implements recursive backtracking, dynamic memory management, undo functionality, score tracking, and puzzle validation.

## Features

- Random solvable Numberlink puzzle generation
- Load puzzle boards from text files
- Manual gameplay mode
- Automatic puzzle solver using recursive backtracking
- Undo system using stack data structure
- Score calculation based on time and moves
- Player scoreboard stored in a file
- Puzzle validation and solvability verification
- Dynamic board allocation
- Menu-driven user interface

## Technologies Used

- C Programming Language
- Dynamic Memory Allocation (`malloc`, `realloc`, `free`)
- Recursion
- Backtracking Algorithm
- Stack Data Structure
- File Handling
- Structures
- Pointers
- Modular Programming

## Project Structure

```
main.c
README.md
SCORE.txt
```

## Compilation

Using GCC:

```bash
gcc main.c -o Numberlink
```

## Run

Linux/macOS

```bash
./Numberlink
```

Windows

```bash
Numberlink.exe
```

## Game Modes

### Manual Mode

- Solve the puzzle manually.
- Undo previous moves.
- Track completion time.
- Score is calculated according to performance.

### Automatic Mode

- Solves the puzzle automatically.
- Uses a recursive backtracking algorithm.
- Displays solution steps.
- Verifies puzzle correctness.

## Learning Objectives

This project demonstrates:

- Recursive backtracking algorithms
- Dynamic memory management
- Stack implementation
- File processing
- Matrix operations
- Puzzle generation and validation
- Data structures in C
- Algorithm design

## Author

**Musab Akten**  
Computer Engineering Student  
Yıldız Technical University
