#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Attendance Record
typedef struct Attendance {
    int studentID;
    char date[11]; // Format: YYYY-MM-DD
    char status[10]; // "Present" or "Absent"
    struct Attendance* next;
} Attendance;

// Head pointer for the linked list
Attendance* head = NULL;

// Function to create a new attendance record
Attendance* createRecord(int id, char date[], char status[]) {
    Attendance* newRecord = (Attendance*)malloc(sizeof(Attendance));
    newRecord->studentID = id;
    strcpy(newRecord->date, date);
    strcpy(newRecord->status, status);
    newRecord->next = NULL;
    return newRecord;
}

// Add attendance record
void addRecord(int id, char date[], char status[]) {
    Attendance* newRecord = createRecord(id, date, status);
    newRecord->next = head;
    head = newRecord;
    printf("Attendance added successfully.\n");
}

// Delete record by studentID and date
void deleteRecord(int id, char date[]) {
    Attendance* temp = head;
    Attendance* prev = NULL;

    while (temp != NULL) {
        if (temp->studentID == id && strcmp(temp->date, date) == 0) {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;
            free(temp);
            printf("Record deleted successfully.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Record not found.\n");
}

// Search attendance by student ID and date
void searchRecord(int id, char date[]) {
    Attendance* temp = head;
    while (temp != NULL) {
        if (temp->studentID == id && strcmp(temp->date, date) == 0) {
            printf("Found: ID=%d, Date=%s, Status=%s\n", temp->studentID, temp->date, temp->status);
            return;
        }
        temp = temp->next;
    }
    printf("Record not found.\n");
}

// Display attendance list for a date
void displayByDate(char date[]) {
    Attendance* temp = head;
    int found = 0;
    printf("Attendance for %s:\n", date);
    while (temp != NULL) {
        if (strcmp(temp->date, date) == 0) {
            printf("ID: %d, Status: %s\n", temp->studentID, temp->status);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found)
        printf("No records found for this date.\n");
}

// Reverse display
void reverseDisplay(Attendance* temp) {
    if (temp == NULL)
        return;
    reverseDisplay(temp->next);
    printf("ID: %d, Date: %s, Status: %s\n", temp->studentID, temp->date, temp->status);
}

// Clone list for admin review
Attendance* cloneList() {
    Attendance* temp = head;
    Attendance* cloneHead = NULL;
    Attendance* cloneTail = NULL;

    while (temp != NULL) {
        Attendance* newRecord = createRecord(temp->studentID, temp->date, temp->status);
        if (cloneHead == NULL) {
            cloneHead = newRecord;
            cloneTail = newRecord;
        } else {
            cloneTail->next = newRecord;
            cloneTail = newRecord;
        }
        temp = temp->next;
    }
    return cloneHead;
}

// Display a linked list
void displayList(Attendance* listHead) {
    Attendance* temp = listHead;
    while (temp != NULL) {
        printf("ID: %d, Date: %s, Status: %s\n", temp->studentID, temp->date, temp->status);
        temp = temp->next;
    }
}

// Main Menu
int main() {
    int choice, id;
    char date[11], status[10];

    while (1) {
        printf("\n--- Student Attendance Monitoring System ---\n");
        printf("1. Add Attendance Record\n");
        printf("2. Delete Attendance Record\n");
        printf("3. Search Attendance Record\n");
        printf("4. Display Attendance for a Date\n");
        printf("5. Reverse Display Attendance\n");
        printf("6. Clone Attendance List (Admin Review)\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Student ID: "); scanf("%d", &id);
                printf("Enter Date (YYYY-MM-DD): "); scanf("%s", date);
                printf("Enter Status (Present/Absent): "); scanf("%s", status);
                addRecord(id, date, status);
                break;

            case 2:
                printf("Enter Student ID to delete: "); scanf("%d", &id);
                printf("Enter Date: "); scanf("%s", date);
                deleteRecord(id, date);
                break;

            case 3:
                printf("Enter Student ID to search: "); scanf("%d", &id);
                printf("Enter Date: "); scanf("%s", date);
                searchRecord(id, date);
                break;

            case 4:
                printf("Enter Date: "); scanf("%s", date);
                displayByDate(date);
                break;

            case 5:
                printf("Reversed Attendance List:\n");
                reverseDisplay(head);
                break;

            case 6: {
                Attendance* clonedList = cloneList();
                printf("Cloned Attendance List for Admin:\n");
                displayList(clonedList);
                break;
            }

            case 7:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
