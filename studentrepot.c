#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int rollno;
    char name[50];
    float marks[3];
    float avg;
    char grade;
};

void calculateGrade(struct Student *s) {
    s->avg = (s->marks[0] + s->marks[1] + s->marks[2]) / 3.0;
    if (s->avg >= 90)
        s->grade = 'A';
    else if (s->avg >= 75)
        s->grade = 'B';
    else if (s->avg >= 60)
        s->grade = 'C';
    else if (s->avg >= 40)
        s->grade = 'D';
    else
        s->grade = 'F';
}

void addStudent() {
    struct Student s;
    FILE *fp = fopen("students.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.rollno);
    printf("Enter Name: ");
    getchar();
    gets(s.name);
    printf("Enter Marks in 3 Subjects:\n");
    for (int i = 0; i < 3; i++) {
        printf("Marks %d: ", i + 1);
        scanf("%f", &s.marks[i]);
    }
    calculateGrade(&s);
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("Record added successfully!\n");
}

void displayAll() {
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n----- All Student Records -----\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nRoll No: %d\nName: %s\nMarks: %.2f, %.2f, %.2f\nAverage: %.2f\nGrade: %c\n",
               s.rollno, s.name, s.marks[0], s.marks[1], s.marks[2], s.avg, s.grade);
    }
    fclose(fp);
}

void searchStudent() {
    int roll, found = 0;
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Roll Number to Search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollno == roll) {
            printf("\nRecord Found!\n");
            printf("Name: %s\nMarks: %.2f, %.2f, %.2f\nAverage: %.2f\nGrade: %c\n",
                   s.name, s.marks[0], s.marks[1], s.marks[2], s.avg, s.grade);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Record not found!\n");
    fclose(fp);
}

void modifyStudent() {
    int roll, found = 0;
    struct Student s;
    FILE *fp = fopen("students.dat", "rb+");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Roll Number to Modify: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollno == roll) {
            printf("Enter New Marks in 3 Subjects:\n");
            for (int i = 0; i < 3; i++) {
                printf("Marks %d: ", i + 1);
                scanf("%f", &s.marks[i]);
            }
            calculateGrade(&s);
            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            printf("Record updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found!\n");
    fclose(fp);
}

void deleteStudent() {
    int roll, found = 0;
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollno != roll)
            fwrite(&s, sizeof(s), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("Record deleted successfully!\n");
    else
        printf("Record not found!\n");
}

void preloadData() {
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        struct Student preloaded[3] = {
            {101, "Neha Thakur", {89, 92, 95}, 0, 'A'},
            {102, "Aman Sharma", {75, 80, 70}, 0, 'B'},
            {103, "Riya Gupta", {60, 65, 55}, 0, 'C'}
        };
        for (int i = 0; i < 3; i++)
            calculateGrade(&preloaded[i]);
        fp = fopen("students.dat", "wb");
        fwrite(preloaded, sizeof(struct Student), 3, fp);
        fclose(fp);
    } else {
        fclose(fp);
    }
}

int main() {
    int choice;
    preloadData();

    while (1) {
        printf("\n===== STUDENT REPORT CARD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Student Record\n");
        printf("4. Modify Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAll();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                modifyStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                printf("Exiting the program... Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
