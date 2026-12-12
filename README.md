# Student Grades Manager

A small menu-driven C program that keeps a list of students and their grades.
You can add a student, show all students, find one by ID, sort them by average,
update a student's grades, delete a student, and print class statistics.

The students are kept in a fixed array of 100, so there is no dynamic memory.

## Files

- `student.h` - the `Student` struct, the constants and the function prototypes
- `student.c` - all the student functions
- `main.c` - the menu and `main()`
- `Makefile` - builds the program

## Build

    make

## Run

    ./students

or:

    make run

## Clean

    make clean
