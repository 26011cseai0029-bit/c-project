#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct StudentInfo {
    int rollNo;
    char fullName[50];
    char branch[20];
    char section;
};

struct StudentInfo s[MAX];
int count = 0;

// Remove newline and extra spaces
void clean(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

// Add student
void addStudent() {
    if (count >= MAX) {
        printf("Directory is full!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &s[count].rollNo);
    getchar();

    printf("Enter Full Name: ");
    fgets(s[count].fullName, 50, stdin);
    clean(s[count].fullName);

    printf("Enter Branch: ");
    fgets(s[count].branch, 20, stdin);
    clean(s[count].branch);

    printf("Enter Section: ");
    scanf(" %c", &s[count].section);

    count++;
    printf("Student added successfully!\n");
}

// Display students
void displayStudents() {
    int i;

    if (count == 0) {
        printf("No records found!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\nRoll No: %d", s[i].rollNo);
        printf("\nName: %s", s[i].fullName);
        printf("\nBranch: %s", s[i].branch);
        printf("\nSection: %c\n", s[i].section);
    }
}

// Search by roll number
void searchRoll() {
    int roll, i;

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].rollNo == roll) {
            printf("Student Found: %s\n", s[i].fullName);
            return;
        }
    }

    printf("Student not found!\n");
}

// Case-insensitive substring search
int matchName(char name[], char key[]) {
    int i, j, k;

    for (i = 0; name[i]; i++) {
        for (j = i, k = 0;
             name[j] && key[k] &&
             tolower((unsigned char)name[j]) ==
             tolower((unsigned char)key[k]);
             j++, k++);

        if (key[k] == '\0')
            return 1;
    }

    return 0;
}

// Search by name
void searchName() {
    char key[50];
    int i, found = 0;

    getchar();
    printf("Enter name or part of name: ");
    fgets(key, 50, stdin);
    clean(key);

    for (i = 0; key[i]; i++)
        key[i] = tolower((unsigned char)key[i]);

    for (i = 0; i < count; i++) {
        if (matchName(s[i].fullName, key)) {
            printf("\n%d %s %s %c\n",
                   s[i].rollNo, s[i].fullName,
                   s[i].branch, s[i].section);
            found = 1;
        }
    }

    if (!found)
        printf("No matching student found!\n");
}

// Filter by branch
void searchBranch() {
    char branch[20];
    int i, found = 0;

    getchar();
    printf("Enter Branch: ");
    fgets(branch, 20, stdin);
    clean(branch);

    for (i = 0; i < count; i++) {
        if (matchName(s[i].branch, branch)) {
            printf("%d %s %s %c\n",
                   s[i].rollNo, s[i].fullName,
                   s[i].branch, s[i].section);
            found = 1;
        }
    }

    if (!found)
        printf("No students in this branch!\n");
}

// Update student
void updateStudent() {
    int roll, i;

    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);
    getchar();

    for (i = 0; i < count; i++) {
        if (s[i].rollNo == roll) {
            printf("Enter New Name: ");
            fgets(s[i].fullName, 50, stdin);
            clean(s[i].fullName);

            printf("Enter New Branch: ");
            fgets(s[i].branch, 20, stdin);
            clean(s[i].branch);

            printf("Enter New Section: ");
            scanf(" %c", &s[i].section);

            printf("Record updated successfully!\n");
            return;
        }
    }

    printf("Student not found!\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n--- STUDENT DIRECTORY ---\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search by Roll Number\n");
        printf("4. Search by Name\n");
        printf("5. Search by Branch\n");
        printf("6. Update Student\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchRoll(); break;
            case 4: searchName(); break;
            case 5: searchBranch(); break;
            case 6: updateStudent(); break;
            case 7: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}