#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    float marks;
    struct Student* next;
};

struct Student* head = NULL;

// Function to create a new node
struct Student* createNode(int roll, char name[], float marks) {
    struct Student* newNode = (struct Student*)malloc(sizeof(struct Student));
    newNode->roll = roll;
    strcpy(newNode->name, name);
    newNode->marks = marks;
    newNode->next = NULL;
    return newNode;
}

// 1. Insert student
void insertStudent(int roll, char name[], float marks) {
    struct Student* newNode = createNode(roll, name, marks);

    if (head == NULL) {
        head = newNode;
    } else {
        struct Student* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Student added successfully!\n");
}

// 2. Display students
void displayStudents() {
    struct Student* temp = head;

    if (temp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    while (temp != NULL) {
        printf("Roll: %d | Name: %s | Marks: %.2f\n", temp->roll, temp->name, temp->marks);
        temp = temp->next;
    }
}

// 3. Search student
void searchStudent(int roll) {
    struct Student* temp = head;

    while (temp != NULL) {
        if (temp->roll == roll) {
            printf("Record Found: Roll: %d | Name: %s | Marks: %.2f\n",
                   temp->roll, temp->name, temp->marks);
            return;
        }
        temp = temp->next;
    }
    printf("Student with roll %d not found.\n", roll);
}

// 4. Delete student
void deleteStudent(int roll) {
    struct Student *temp = head, *prev = NULL;

    if (temp != NULL && temp->roll == roll) {
        head = temp->next;
        free(temp);
        printf("Record deleted successfully!\n");
        return;
    }

    while (temp != NULL && temp->roll != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Record not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("Record deleted successfully!\n");
}

// 5. Update student
void updateStudent(int roll) {
    struct Student* temp = head;

    while (temp != NULL) {
        if (temp->roll == roll) {
            printf("Enter new name: ");
            scanf("%s", temp->name);
            printf("Enter new marks: ");
            scanf("%f", &temp->marks);
            printf("Record updated!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Record not found!\n");
}

// 6. Sort students by marks
void sortStudents() {
    if (head == NULL) return;

    struct Student *i, *j;
    int tempRoll;
    float tempMarks;
    char tempName[50];

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->marks < j->marks) {
                tempRoll = i->roll;
                i->roll = j->roll;
                j->roll = tempRoll;

                strcpy(tempName, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, tempName);

                tempMarks = i->marks;
                i->marks = j->marks;
                j->marks = tempMarks;
            }
        }
    }
    printf("Students sorted by marks!\n");
}

// MAIN FUNCTION
int main() {
    int choice, roll;
    char name[50];
    float marks;

    while (1) {
        printf("\n----- Student Management System -----\n");
        printf("1. Add Student\n2. Display Students\n3. Search Student\n");
        printf("4. Delete Student\n5. Update Student\n6. Sort by Marks\n7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter roll: ");
                scanf("%d", &roll);
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter marks: ");
                scanf("%f", &marks);
                insertStudent(roll, name, marks);
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                printf("Enter roll to search: ");
                scanf("%d", &roll);
                searchStudent(roll);
                break;

            case 4:
                printf("Enter roll to delete: ");
                scanf("%d", &roll);
                deleteStudent(roll);
                break;

            case 5:
                printf("Enter roll to update: ");
                scanf("%d", &roll);
                updateStudent(roll);
                break;

            case 6:
                sortStudents();
                break;

            case 7:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
