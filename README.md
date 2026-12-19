# Student Management System

A console-based C++ application for managing student records. Data is saved to a text file, so records stay between runs.

## Features
- Add, view, update and delete students
- Search by ID or by name
- Show the top student and the average GPA
- Input validation and automatic file saving

## Concepts used
Structs, vectors, file handling (`ifstream` / `ofstream`), string streams, functions, input validation.

## Build and run
```
g++ main.cpp -o sms
./sms
```
On Windows, run `sms.exe`.

## Data format
Records are stored in `students.txt` as comma-separated lines:
`id,name,age,course,gpa`
