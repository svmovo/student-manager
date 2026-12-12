#include <stdio.h>
#include "student.h"

void add_student(Student *list, int *count)
{
    Student *s;
    int id;
    int i;

    if (*count == MAX_STUDENTS) {
        printf("List is full!\n");
        return;
    }

    printf("ID: ");
    scanf("%d", &id);

    if (find_student(list, *count, id) != NULL) {
        printf("ID already exists!\n");
        return;
    }

    s = &list[*count];
    s->id = id;

    printf("Name: ");
    scanf(" %49[^\n]", s->name);

    for (i = 0; i < NUM_GRADES; i++) {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);
    (*count)++;
    printf("Student added.\n");
}

float compute_average(const Student *s)
{
    float sum = 0;
    int i;

    for (i = 0; i < NUM_GRADES; i++) {
        sum = sum + s->grades[i];
    }

    return sum / NUM_GRADES;
}

void print_student(const Student *s)
{
    printf("%-6d%-20s%7.1f%7.1f%7.1f   avg: %.2f\n",
           s->id, s->name,
           s->grades[0], s->grades[1], s->grades[2],
           s->average);
}

void print_all(const Student *list, int count)
{
    const Student *p;

    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    for (p = list; p < list + count; p++) {
        print_student(p);
    }
}

Student *find_student(Student *list, int count, int id)
{
    Student *p;

    for (p = list; p < list + count; p++) {
        if (p->id == id) {
            return p;
        }
    }

    return NULL;
}

void swap_students(Student *a, Student *b)
{
    Student temp = *a;

    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    int i;
    int j;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (list[j].average < list[j + 1].average) {
                swap_students(&list[j], &list[j + 1]);
            }
        }
    }
}

void update_grades(Student *s)
{
    int i;

    for (i = 0; i < NUM_GRADES; i++) {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);
    printf("Grades updated.\n");
}

int delete_student(Student *list, int *count, int id)
{
    Student *s;
    Student *p;

    s = find_student(list, *count, id);

    if (s == NULL) {
        return 0;
    }

    for (p = s; p < list + *count - 1; p++) {
        *p = *(p + 1);
    }

    (*count)--;
    return 1;
}

void print_stats(const Student *list, int count)
{
    const Student *best;
    const Student *worst;
    const Student *p;
    float sum = 0;

    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    best = list;
    worst = list;

    for (p = list; p < list + count; p++) {
        if (p->average > best->average) {
            best = p;
        }
        if (p->average < worst->average) {
            worst = p;
        }
        sum = sum + p->average;
    }

    printf("Highest average: %.2f (%s)\n", best->average, best->name);
    printf("Lowest average:  %.2f (%s)\n", worst->average, worst->name);
    printf("Class average:   %.2f\n", sum / count);
}

float read_grade(int number)
{
    float grade;

    printf("Grade %d: ", number);
    scanf("%f", &grade);

    while (grade < 0 || grade > 100) {
        printf("Grade must be between 0 and 100.\n");
        printf("Grade %d: ", number);
        scanf("%f", &grade);
    }

    return grade;
}
