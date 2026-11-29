# mechanoSolve

### A Console-Based Numerical Solver, Cheatsheet and Unit Converter for Introductory Engineering Mechanics

**Developed by:** Khadija Irshad  
**CMS ID:** 133-26-0010  
**Department:** Computer Systems Engineering  
**University:** Sukkur IBA University  
**Course:** CSE-122 – Computer Programming  
**Semester:** Fall 2026

---

## Project Overview

mechanoSolve is a menu-driven C++ console application designed to assist students in solving introductory engineering mechanics problems, reviewing important formulas, and converting commonly used physical units.

The project combines numerical calculations, a formula reference section, and a unit conversion utility in one application.

## Key Features

### 1. Numerical Solver
Provides numerical solutions for introductory engineering mechanics topics, including:
- Kinematics
- Projectile Motion
- Forces and Friction
- Work and Energy
- Collisions

### 2. Engineering Mechanics Cheatsheet
Provides a quick reference to important engineering mechanics topics, formulas, and related information across six topics.

### 3. Unit Converter
Converts values across 12 categories:
- Temperature
- Length
- Mass
- Time
- Speed
- Area
- Volume
- Force
- Pressure
- Energy
- Power
- Angle

## Technologies Used

- **Programming Language:** C++
- **Compiler:** GNU G++ (g++)
- **Interface:** Console-based menu system

## Project Structure

```text
mechanoSolve/
│
├── main.cpp
├── banner.h
├── quote.h
├── input.h
├── solver.h
├── cheatsheet.h
├── conversion.h
│
├── README.md
├── REPORT.pdf
├── AI_DISCLOSURE.md
│
├── docs/
│   ├── flowchart.png
│   └── screenshots/
│
└── tests/
    └── test-cases.md
```

## How to Compile and Run

### Requirements
- A C++ compiler (G++ recommended)
- Visual Studio Code or another C++ development environment

### Compilation

```bash
g++ main.cpp -o mechanoSolve
```

### Run on Windows

```bash
mechanoSolve.exe
```

### Run on Linux/macOS

```bash
./mechanoSolve
```

## Project Documentation

- [IEEE Project Report](REPORT.pdf)
- [AI Use Disclosure](AI_DISCLOSURE.md)
- [Project Flowchart](docs/flowchart.png)
- [Test Cases](tests/test-cases.md)

## Screenshots

Program screenshots demonstrating the main menu, numerical solver, cheatsheet, unit converter, and input validation are included in:

`docs/screenshots/`

## Learning Outcomes

Through this project, the development process involved:
- Applying C++ programming fundamentals.
- Organizing code using multiple header files.
- Implementing menu-driven program logic.
- Applying mathematical and physics formulas.
- Performing unit conversions.
- Handling user input and validating entries.

## Author

**Khadija Irshad**  
Computer Systems Engineering  
Sukkur IBA University

**Course:** CSE-122 – Computer Programming  
**Semester:** Fall 2026