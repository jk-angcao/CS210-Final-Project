# CS210-Final-Project: Student Database
Aleyah Alfaro and 
John Kyle Angcao

AI Disclosure:
ChatGPT was used to assist in the creation of the base code, and was used to create the test file.

## Problem Statement
Teachers have a lot of students to keep track of. This project aims to helps organize basic student data and manage meetings between student and teacher.

## Build Instructions

### Requirements

- A C++ compiler with C++17 support, such as `g++`.

### Compile

From the project directory, run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic database_student.cpp -o database_student
```

### Run

On Linux or macOS:

```bash
./database_student
```

On Windows using MinGW:

```bash
database_student.exe
```

## Current Data Structures
The project uses the following data structures:
1. AVL Tree
   - Stores students by ID.
   - Keeps records balanced and displays them in sorted order.
2. Max-heap / Priority Queue
   - Organizes students by GPA.
   - Allows the student with the highest GPA to be accessed first.
3. Linked-list Queue
   - Stores meeting requests in first-in, first-out order.
4. Hash table (unordered_map)
   - Stores students by using their ID number.
   - Provides O(1) student searchup.
