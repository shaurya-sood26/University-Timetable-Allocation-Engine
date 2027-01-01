# University Timetable Allocation Engine

A command-line-based university timetable scheduling and classroom allocation system developed using C and various algorithmic techniques.

## Overview

The University Timetable Allocation Engine addresses academic scheduling and resource allocation problems by applying concepts from Data Structures and Design and Analysis of Algorithms (DAA).

The system allows users to manage faculty, courses, classrooms and time slots, and generate timetables using different scheduling algorithms.

## Key Features

- Faculty, course, classroom and time slot management.
- Manual and automated timetable allocation.
- Multiple algorithm-based scheduling approaches.
- Classroom allocation using Interval Partitioning.
- Course sorting and searching.
- Scheduling algorithm comparison.
- Input validation and duplicate ID detection.
- Persistent data storage using binary file handling.
- Menu-driven command-line interface.

## Application Screenshots

### Main Menu
![Main Menu](main_menu.png)

### Generated Timetable
![Generated Timetable](generated_timetable.png)

### Scheduling Algorithm Comparison
![Algorithm Comparison](algorithm_comparison.png)

## Algorithms Used

| Algorithm | Application |
|---|---|
| Greedy Algorithm | Timetable generation |
| Backtracking | Constraint-based scheduling |
| Branch and Bound | Timetable scheduling |
| Interval Partitioning | Classroom allocation |
| Merge Sort | Sorting courses by ID |
| Binary Search | Searching courses by ID |

## Technologies and Concepts

- C Programming Language
- Data Structures
- Design and Analysis of Algorithms
- Structures and Enumerations
- Binary File Handling
- Modular Programming
- Command-Line Interface (CLI)

## Project Structure

```text
University-Timetable-Allocation-Engine/
├── algorithms/
│   ├── interval_partitioning.c
│   ├── searching.c
│   └── sorting.c
├── data/
│   ├── data.c
│   └── data.h
├── scheduling/
│   ├── backtracking.c
│   ├── branch_bound.c
│   ├── greedy.c
│   ├── scheduler.c
│   └── scheduler.h
├── main.c
├── models.h
├── .gitignore
└── README.md
```

## Installation and Setup

### Prerequisites

- GCC Compiler
- Git (for cloning the repository)

### 1. Clone the repository

```bash
git clone https://github.com/shaurya-sood26/University-Timetable-Allocation-Engine.git
```

### 2. Navigate to the project directory

```bash
cd University-Timetable-Allocation-Engine
```

### 3. Compile the program

```bash
gcc -I. -Idata -Ischeduling main.c data/data.c algorithms/interval_partitioning.c algorithms/searching.c algorithms/sorting.c scheduling/backtracking.c scheduling/branch_bound.c scheduling/greedy.c scheduling/scheduler.c -o timetable.exe
```

### 4. Run the application

On Windows:

```bash
.\timetable.exe
```

## How to Use

1. Add faculty members.
2. Add courses and assign faculty.
3. Add classrooms with their capacities and room types.
4. Define available time slots.
5. Select a scheduling algorithm.
6. Generate and display the timetable.
7. Compare different scheduling approaches.

The application automatically saves data in a locally generated `data.bin` file.

## Learning Outcomes

- Practical implementation of scheduling algorithms.
- Understanding resource allocation and scheduling constraints.
- Application of sorting and searching techniques.
- Modular software development using C.
- Persistent storage through binary file handling.

## Author

**Shaurya Sood**

B.Tech Computer Science and Engineering 
UPES, Dehradun

- GitHub: https://github.com/shaurya-sood26
- LinkedIn: https://www.linkedin.com/in/soodshaurya26/
