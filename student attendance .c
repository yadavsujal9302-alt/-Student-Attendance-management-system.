#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    int attendance; // 1 = Present, 0 = Absent
};

void addStudent() {
    FILE *fp = fopen("attendance.txt", "a");
    struct Student s;

    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    s.attendance = 0;

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

void markAttendance() {
    FILE *fp = fopen("attendance.txt", "r+");
    struct Student s;
    int roll, found = 0;

    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("\nEnter Roll Number to mark attendance: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            printf("Mark Attendance (1 = Present, 0 = Absent): ");
            scanf("%d", &s.attendance);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("Attendance marked successfully!\n");
    else
        printf("Student not found!\n");
}

void viewAttendance() {
    FILE *fp = fopen("attendance.txt", "r");
    struct Student s;

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\nRoll\tName\t\tAttendance\n");
    printf("---------------------------------\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%d\t%s\t\t%s\n",
               s.roll,
               s.name,
               s.attendance ? "Present" : "Absent");
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n=== Student Attendance Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Mark Attendance\n");
        printf("3. View Attendance\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                markAttendance();
                break;
            case 3:
                viewAttendance();
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
