#include <stdio.h>
#include <stdlib.h>

#define SIZE 5 // Maximum size of the Circular Queue

int items[SIZE];
int front = -1;
int rear = -1;

// Check if the queue is full
int isFull() {
    if ((front == 0 && rear == SIZE - 1) || (front == rear + 1)) {
        return 1;
    }
    return 0;
}

// Check if the queue is empty
int isEmpty() {
    if (front == -1) {
        return 1;
    }
    return 0;
}

// Add an element to the queue (Enqueue)
void enqueue(int element) {
    if (isFull()) {
        printf("\nQueue is full! (Overflow)\n");
    } else {
        if (front == -1) { // If inserting the first element
            front = 0;
        }
        rear = (rear + 1) % SIZE; // Circular increment
        items[rear] = element;
        printf("\nInserted -> %d\n", element);
    }
}

// Remove an element from the queue (Dequeue)
int dequeue() {
    int element;
    if (isEmpty()) {
        printf("\nQueue is empty! (Underflow)\n");
        return -1;
    } else {
        element = items[front];
        if (front == rear) { // Queue has only one element, so reset pointers after deletion
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % SIZE; // Circular increment
        }
        return element;
    }
}

// Display the elements of the queue
void display() {
    int i;
    if (isEmpty()) {
        printf("\nQueue is empty!\n");
    } else {
        printf("\nFront -> %d", front);
        printf("\nItems -> ");
        for (i = front; i != rear; i = (i + 1) % SIZE) {
            printf("%d ", items[i]);
        }
        printf("%d ", items[i]); // Print the last element (at rear)
        printf("\nRear -> %d\n", rear);
    }
}

// Main function providing a menu-driven interface
int main1() {
    int choice, value, deletedItem;

    while (1) {
        printf("\n*** CIRCULAR QUEUE MENU ***\n");
        printf("1. Enqueue (Insert)\n");
        printf("2. Dequeue (Delete)\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            case 2:
                deletedItem = dequeue();
                if (deletedItem != -1) {
                    printf("\nDeleted element -> %d\n", deletedItem);
                }
                break;
            case 3:
                display();
                break;
            case 4:
                printf("\nExiting program...\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 4.\n");
        }
    }
    return 0;
}
