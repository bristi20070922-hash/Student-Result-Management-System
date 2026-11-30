/*
 * Student Result Management System (C language)
 * Concepts: structures (in place of classes/objects), arrays, functions,
 *           conditional statements, loops, input validation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define NUM_SUBJECTS 5
#define MAX_MARK 100
#define PASS_MARK 40
#define NAME_LEN 50
#define ID_LEN 20

const char *SUBJECTS[NUM_SUBJECTS] = {
    "Mathematics", "Physics", "Chemistry", "English", "Computer Science"
};

/* Structure holding one student's data */
typedef struct {
    long long rollNo;             /* roll numbers are 11 digits, too big for int */
    char studentId[ID_LEN];
    char name[NAME_LEN];
    int marks[NUM_SUBJECTS];      /* subject-wise marks (array) */
    int total;
    float percentage;
    char grade[3];
    char result[5];
} Student;

Student students[MAX_STUDENTS];   /* array of structures */
int count = 0;

/* ---------- Input helpers ---------- */

void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt, int min, int max) {
    char line[50];
    char *end;
    long v;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        v = strtol(line, &end, 10);
        if (line[0] == '\0' || *end != '\0') {
            printf("Invalid input. Please enter a number.\n");
        } else if (v < min || v > max) {
            printf("Please enter a value between %d and %d.\n", min, max);
        } else {
            return (int)v;
        }
    }
}

long long readRoll(const char *prompt) {
    char line[50];
    char *end;
    long long v;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        v = strtoll(line, &end, 10);
        if (line[0] == '\0' || *end != '\0' || v < 1) {
            printf("Invalid roll number. Enter a positive number.\n");
        } else {
            return v;
        }
    }
}

/* Name must contain only letters, spaces and dots */
int isValidName(const char *name) {
    int i, letters = 0;
    for (i = 0; name[i] != '\0'; i++) {
        if (isalpha((unsigned char)name[i])) letters++;
        else if (name[i] != ' ' && name[i] != '.') return 0;
    }
    return letters > 0;
}

/* ---------- Search helpers ---------- */

int findByRoll(long long roll) {
    int i;
    for (i = 0; i < count; i++)
        if (students[i].rollNo == roll) return i;
    return -1;
}

int findById(const char *id) {
    int i;
    for (i = 0; i < count; i++)
        if (strcmp(students[i].studentId, id) == 0) return i;
    return -1;
}

/* ---------- Result calculation ---------- */

void assignGrade(Student *s) {
    float p = s->percentage;
    if (p >= 90)      strcpy(s->grade, "A+");
    else if (p >= 80) strcpy(s->grade, "A");
    else if (p >= 70) strcpy(s->grade, "B");
    else if (p >= 60) strcpy(s->grade, "C");
    else if (p >= 50) strcpy(s->grade, "D");
    else if (p >= 40) strcpy(s->grade, "E");
    else              strcpy(s->grade, "F");
}

void calculateResult(Student *s) {
    int i, failedAny = 0;
    s->total = 0;
    for (i = 0; i < NUM_SUBJECTS; i++) {
        s->total += s->marks[i];
        if (s->marks[i] < PASS_MARK) failedAny = 1;
    }
    s->percentage = (float)s->total / (NUM_SUBJECTS * MAX_MARK) * 100;
    assignGrade(s);
    if (failedAny) {
        strcpy(s->result, "FAIL");
        strcpy(s->grade, "F");
    } else {
        strcpy(s->result, "PASS");
    }
}

void readMarks(Student *s) {
    int i;
    char prompt[80];
    for (i = 0; i < NUM_SUBJECTS; i++) {
        sprintf(prompt, "Enter marks in %s (0-%d): ", SUBJECTS[i], MAX_MARK);
        s->marks[i] = readInt(prompt, 0, MAX_MARK);
    }
    calculateResult(s);
}

/* ---------- Display ---------- */

void displayStudent(const Student *s) {
    int i;
    printf("--------------------------------------------\n");
    printf("Roll No    : %lld\n", s->rollNo);
    printf("Student ID : %s\n", s->studentId);
    printf("Name       : %s\n", s->name);
    for (i = 0; i < NUM_SUBJECTS; i++)
        printf("  %-18s: %d\n", SUBJECTS[i], s->marks[i]);
    printf("Total      : %d/%d\n", s->total, NUM_SUBJECTS * MAX_MARK);
    printf("Percentage : %.2f%%\n", s->percentage);
    printf("Grade      : %s\n", s->grade);
    printf("Result     : %s\n", s->result);
    printf("--------------------------------------------\n");
}

/* ---------- Menu operations ---------- */

void addStudent(void) {
    Student s;
    char tmp[ID_LEN];

    if (count >= MAX_STUDENTS) {
        printf("Error: Student list is full.\n");
        return;
    }

    s.rollNo = readRoll("Enter roll number: ");
    if (findByRoll(s.rollNo) != -1) {
        printf("Error: Roll number already exists.\n");
        return;
    }

    printf("Enter student ID: ");
    readLine(tmp, sizeof(tmp));
    if (tmp[0] == '\0' || findById(tmp) != -1) {
        printf("Error: Student ID is empty or already exists.\n");
        return;
    }
    strcpy(s.studentId, tmp);

    printf("Enter student name: ");
    readLine(s.name, sizeof(s.name));
    if (!isValidName(s.name)) {
        printf("Error: Invalid name (use letters, spaces and dots only).\n");
        return;
    }

    readMarks(&s);
    students[count++] = s;
    printf("Student record added successfully.\n");
}

void displayAll(void) {
    int i;
    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    for (i = 0; i < count; i++)
        displayStudent(&students[i]);
}

void searchStudent(void) {
    char key[ID_LEN];
    int idx = -1, i, allDigits = 1;

    printf("Enter roll number or student ID: ");
    readLine(key, sizeof(key));

    for (i = 0; key[i] != '\0'; i++)
        if (!isdigit((unsigned char)key[i])) allDigits = 0;

    if (key[0] != '\0' && allDigits)
        idx = findByRoll(strtoll(key, NULL, 10));
    if (idx == -1)
        idx = findById(key);

    if (idx == -1) printf("Student not found.\n");
    else displayStudent(&students[idx]);
}

void updateMarks(void) {
    long long roll = readRoll("Enter roll number: ");
    int idx = findByRoll(roll);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    readMarks(&students[idx]);
    printf("Marks updated.\n");
    displayStudent(&students[idx]);
}

void overallResult(void) {
    int i, pass = 0, fail = 0, top = 0;
    float sum = 0;

    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].result, "PASS") == 0) pass++;
        else fail++;
        sum += students[i].percentage;
        if (students[i].percentage > students[top].percentage) top = i;
    }
    printf("\n----- OVERALL RESULT -----\n");
    printf("Total students : %d\n", count);
    printf("Passed         : %d\n", pass);
    printf("Failed         : %d\n", fail);
    printf("Class average  : %.2f%%\n", sum / count);
    printf("Topper         : %s (%.2f%%)\n", students[top].name, students[top].percentage);
}

/* ---------- Main ---------- */

int main(void) {
    int choice;
    do {
        printf("\n===== STUDENT RESULT MANAGEMENT SYSTEM =====\n");
        printf("1. Add a new student record\n");
        printf("2. Display all student records\n");
        printf("3. Search student by roll number / student ID\n");
        printf("4. Update subject-wise marks\n");
        printf("5. Display overall class result\n");
        printf("6. Exit\n");
        choice = readInt("Enter your choice: ", 1, 6);

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateMarks();   break;
            case 5: overallResult(); break;
            case 6: printf("Thank you! Exiting...\n"); break;
        }
    } while (choice != 6);

    return 0;
}
