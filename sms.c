#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct student {
    char name[50];
    int idno;
    float marks;
};

int add_details(int n);
int update_details(int n, struct student *y);
int search_details();
int display_details();
int delete_details();

int main() {
    struct student x[10];
    int choice, n;

    printf("STUDENT MANAGEMENT SYSTEM\n");
    printf("1. Add details\n");
    printf("2. Update details\n");
    printf("3. Search details\n");
    printf("4. Display all details\n");
    printf("5. Delete details\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter how many students you want to add: ");
            scanf("%d", &n);
            add_details(n);
            break;
        case 2:
            update_details(n, x);
            break;
        case 3:
            search_details();
            break;
        case 4:
            display_details();
            break;
        case 5:
            delete_details();
            break;
        case 6:
            exit(0);
        default:
            printf("Invalid choice!\n");
    }
    return 0;
}

/* ---------------- Add Student Details ---------------- */
int add_details(int n) {
    struct student x;
    FILE *fp = fopen("student.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter student name: ");
        scanf("%s", x.name);
        printf("Enter ID no: ");
        scanf("%d", &x.idno);
        printf("Enter marks: ");
        scanf("%f", &x.marks);

        fprintf(fp, "%s\n%d\n%.2f\n", x.name, x.idno, x.marks);
    }

    fclose(fp);
    printf("Details added successfully!\n");
    return 0;
}

/* ---------------- Update Student Details ---------------- */
int update_details(int n, struct student *y) {
    int search, found = 0;
    struct student x;
    FILE *fp = fopen("student.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Enter ID number of the student to update: ");
    scanf("%d", &search);

    while (fscanf(fp, "%s%d%f", x.name, &x.idno, &x.marks) == 3) {
        if (x.idno == search) {
            found = 1;
            printf("Enter new name: ");
            scanf("%s", x.name);
            printf("Enter new ID: ");
            scanf("%d", &x.idno);
            printf("Enter new marks: ");
            scanf("%f", &x.marks);
        }
        fprintf(temp, "%s\n%d\n%.2f\n", x.name, x.idno, x.marks);
    }

    fclose(fp);
    fclose(temp);

    remove("student.txt");
    rename("temp.txt", "student.txt");

    if (found)
        printf("Record updated successfully!\n");
    else
        printf("No student found with that ID.\n");

    return 0;
}

/* ---------------- Search Student Details ---------------- */
int search_details() {
    struct student x;
    int id, found = 0;

    FILE *fp = fopen("student.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Enter ID number to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%s%d%f", x.name, &x.idno, &x.marks) == 3) {
        if (x.idno == id) {
            found = 1;
            printf("\nStudent found!\n");
            printf("Name: %s\nID: %d\nMarks: %.2f\n", x.name, x.idno, x.marks);
            break;
        }
    }

    if (!found)
        printf("No student found with that ID.\n");

    fclose(fp);
    return 0;
}

/* ---------------- Display All Student Details ---------------- */
int display_details() {
    struct student x;
    FILE *fp = fopen("student.txt", "r");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("\n--- Student Details ---\n");
    while (fscanf(fp, "%s%d%f", x.name, &x.idno, &x.marks) == 3) {
        printf("Name: %s\nID: %d\nMarks: %.2f\n\n", x.name, x.idno, x.marks);
    }

    fclose(fp);
    return 0;
}

/* ---------------- Delete Student Details ---------------- */
int delete_details() {
    struct student x;
    int id, found = 0;
    FILE *fp = fopen("student.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Enter ID number of student to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%s%d%f", x.name, &x.idno, &x.marks) == 3) {
        if (x.idno != id) {
            fprintf(temp, "%s\n%d\n%.2f\n", x.name, x.idno, x.marks);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("student.txt");
    rename("temp.txt", "student.txt");

    if (found)
        printf("Record deleted successfully!\n");
    else
        printf("No student found with that ID.\n");

    return 0;
}
