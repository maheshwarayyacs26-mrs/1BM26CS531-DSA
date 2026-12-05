#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int items[SIZE];
int front = -1, rear = -1;

int isFull() {
    if ((front == 0 && rear == SIZE - 1) || (front == rear + 1)) return 1;
    return 0;
}

int isEmpty() {
    if (front == -1) return 1;
    return 0;
}

void enqueue(int element) {
    if (isFull()) {
        printf("\nQueue is full! Overflow condition.\n");
    } else {
        if (front == -1) front = 0;
        rear = (rear + 1) % SIZE;
        items[rear] = element;
        printf("\nInserted -> %d\n", element);
    }
}

int dequeue() {
    int element;
    if (isEmpty()) {
        printf("\nQueue is empty! Underflow condition.\n");
        return -1;
    } else {
        element = items[front];
        if (front == rear) {
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % SIZE;
        }
        printf("\nDeleted -> %d\n", element);
        return element;
    }
}

void display() {
    int i;
    if (isEmpty()) {
        printf("\nEmpty Queue\n");
    } else {
        printf("\nFront -> %d ", front);
        printf("\nItems -> ");
        for (i = front; i != rear; i = (i + 1) % SIZE) {
            printf("%d ", items[i]);
        }
        printf("%d ", items[i]);
        printf("\nRear -> %d\n", rear);
    }
}

int main() {
    int choice, value;

    while (1) {
        printf("\n****** CIRCULAR QUEUE MENU ******\n");
        printf("1. Enqueue (Insert)\n");
        printf("2. Dequeue (Delete)\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        // If scanf fails to read a number, it will clear the character to prevent an infinite crash loop
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }

        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                if (scanf("%d", &value) == 1) {
                    enqueue(value);
                } else {
                    printf("\nInvalid input! Must be a number.\n");
                    while (getchar() != '\n');
                }
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("\nExiting program...\n");
                printf("Press ENTER one more time to safely close this window.");
                while (getchar() != '\n'); // clear remaining characters
                getchar(); // hold window open
                exit(0);
            default:
                printf("\nInvalid choice! Please type a number between 1 and 4.\n");
        }

        // This forces the screen to hold until you press enter after any action
        printf("\nPress ENTER to return to the menu...");
        while (getchar() != '\n'); // clear buffer
        getchar(); // wait for user
    }
    return 0;
}
