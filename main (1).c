#include <stdio.h>
#include <stdlib.h>

// Structure for a Node
struct Node {
    int data;
    struct Node* next;
};

// Create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Insertion at the first position
void insertAtFirst(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
    printf("-> %d inserted at the beginning.\n", data);
}

// Insertion at any position (0-indexed)
void insertAtPosition(struct Node** head, int data, int position) {
    if (position < 0) {
        printf("-> Invalid position!\n");
        return;
    }
    if (position == 0) {
        insertAtFirst(head, data);
        return;
    }
    struct Node* newNode = createNode(data);
    struct Node* temp = *head;
    for (int i = 0; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("-> Position out of bounds! Cannot insert %d.\n", data);
        free(newNode);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    printf("-> %d inserted at position %d.\n", data, position);
}

// Insertion at the end of the list
void insertAtEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        printf("-> %d inserted at the end.\n", data);
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("-> %d inserted at the end.\n", data);
}

// Deletion of the first element
void deleteFirst(struct Node** head) {
    if (*head == NULL) {
        printf("-> List is empty! Nothing to delete.\n");
        return;
    }
    struct Node* temp = *head;
    *head = (*head)->next;
    printf("-> Deleted first element: %d\n", temp->data);
    free(temp);
}

// Deletion of a specified element (by value)
void deleteSpecified(struct Node** head, int key) {
    if (*head == NULL) {
        printf("-> List is empty! Cannot delete.\n");
        return;
    }
    struct Node* temp = *head;
    struct Node* prev = NULL;

    if (temp != NULL && temp->data == key) {
        *head = temp->next;
        printf("-> Deleted specified element: %d\n", temp->data);
        free(temp);
        return;
    }
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("-> Element %d not found in the list.\n", key);
        return;
    }
    prev->next = temp->next;
    printf("-> Deleted specified element: %d\n", temp->data);
    free(temp);
}

// Deletion of the last element
void deleteLast(struct Node** head) {
    if (*head == NULL) {
        printf("-> List is empty! Nothing to delete.\n");
        return;
    }
    struct Node* temp = *head;
    if (temp->next == NULL) {
        *head = NULL;
        printf("-> Deleted last element: %d\n", temp->data);
        free(temp);
        return;
    }
    struct Node* prev = NULL;
    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }
    prev->next = NULL;
    printf("-> Deleted last element: %d\n", temp->data);
    free(temp);
}

// Display the contents of the linked list
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("\nLinked List is empty.\n");
        return;
    }
    struct Node* temp = head;
    printf("\nLinked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;
    int choice, val, pos;

    while (1) {
        printf("\n=================================");
        printf("\n   SINGLY LINKED LIST MENU");
        printf("\n=================================");
        printf("\n1. Insert at First Position");
        printf("\n2. Insert at End");
        printf("\n3. Insert at Any Position");
        printf("\n4. Delete First Element");
        printf("\n5. Delete Last Element");
        printf("\n6. Delete Specified Element");
        printf("\n7. Display List");
        printf("\n8. Exit Program");
        printf("\n=================================");
        printf("\nEnter choice (1-8): ");

        // Buffer safety step: If input is not a number, clear it out
        if (scanf("%d", &choice) != 1) {
            printf("\n[!] Please input a valid selection number!\n");
            while (getchar() != '\n'); // clears bad input
            continue;
        }

        if (choice == 8) {
            printf("\nExiting application loop...\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter data to insert: ");
                scanf("%d", &val);
                insertAtFirst(&head, val);
                break;
            case 2:
                printf("Enter data to insert: ");
                scanf("%d", &val);
                insertAtEnd(&head, val);
                break;
            case 3:
                printf("Enter data to insert: ");
                scanf("%d", &val);
                printf("Enter index position (0-based): ");
                scanf("%d", &pos);
                insertAtPosition(&head, val, pos);
                break;
            case 4:
                deleteFirst(&head);
                break;
            case 5:
                deleteLast(&head);
                break;
            case 6:
                printf("Enter element value to delete: ");
                scanf("%d", &val);
                deleteSpecified(&head, val);
                break;
            case 7:
                displayList(head);
                break;
            default:
                printf("\n[!] Invalid selection! Try again.\n");
        }
    }

    // THE FIX: Clears input buffer and stops the terminal from closing
    while (getchar() != '\n');
    printf("\nExecution finished. Press ENTER to close this window...");
    getchar();

    return 0;
}


