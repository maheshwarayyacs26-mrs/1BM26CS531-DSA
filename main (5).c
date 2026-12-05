#include <stdio.h>
#include <stdlib.h>

// Structure Definition
struct node {
    int data;
    struct node *next;
};

// Global head pointer variable used across functions
struct node *head = NULL;

// Helper function to insert nodes at the end to quickly test your code
void insert_end(int value) {
    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    new_node->data = value;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
}

// 1. Search Function (Based on your exact logic)
void search() {
    struct node *ptr;
    int item, i = 0;
    ptr = head;

    if (ptr == NULL) {
        printf("\n Empty list\n");
    }
    else {
        printf("\n enter the element you want to search \n");
        scanf("%d", &item); // Fixed: added missing & operator

        int found = 0;
        while (ptr != NULL) {
            if (ptr->data == item) {
                printf(" item found at location %d\n", i + 1);
                found = 1;
                break; // Break prevents infinite loop/duplicate messaging
            }
            i++;
            ptr = ptr->next;
        }
        if (!found) {
            printf("\n item not found\n");
        }
    }
}

// 2. Count Nodes Function (Based on your exact logic)
void Count_nodes() {
    struct node* temp = head; /* temp pointer points to head */
    int count = 0;            /* Initialize count variable */

    /* Traverse the linked list and maintain the count */
    while (temp != NULL) {
        temp = temp->next;
        count++;
    }
    /* Print the total count. */
    printf("\n Total no. of nodes is %d\n", count);
}

// 3. Concatenation Function (Based on your exact logic)
// To keep it simple, it takes head and concatenates an independent temporary list to it
void concat(struct node *head1, struct node *head2) {
    struct node *temp1, *temp2;
    temp1 = head1;
    temp2 = head2;

    if (temp1 == NULL) {
        head = temp2;
        return;
    }

    while (temp1->next != NULL) { // Fixed operator space issue
        temp1 = temp1->next;
    }
    temp1->next = temp2;

    printf("\n the concatenated list is \n");
    temp1 = head1;
    while (temp1 != NULL) {
        printf("%d -> ", temp1->data);
        temp1 = temp1->next;
    }
    printf("NULL\n");
}

// 4. Sorting Function (Based on your exact logic)
void sort() {
    struct node *i, *j;
    int temp;

    if (head == NULL) return;

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data > j->data) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
    printf("\n List sorted successfully.\n");
}

// 5. Reversing Function (Based on your exact logic)
void reverse() {
    struct node *prev, *curr, *nextn;
    prev = NULL;
    curr = nextn = head;

    while (nextn != NULL) { // Fixed operator space issue
        nextn = nextn->next;
        curr->next = prev;
        prev = curr;
        curr = nextn;
    }
    head = prev;
    printf("\n List reversed successfully.\n");
}

// Display function to print current structural state
void display() {
    struct node *temp = head;
    if (temp == NULL) {
        printf("List is empty.\n");
        return;
    }
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Main interactive menu-driven driver
int main() {
    int choice, value;
    struct node *second_list_head = NULL; // Created to support your 'concat' operation target

    // Creating a static temporary second list for the concatenation feature test
    struct node *n1 = (struct node*)malloc(sizeof(struct node));
    struct node *n2 = (struct node*)malloc(sizeof(struct node));
    n1->data = 100;
    n2->data = 200;
    n1->next = n2;
    n2->next = NULL;
    second_list_head = n1;

    while (1) {
        printf("\n*** MENU ***\n");
        printf("1. Insert an Element\n");
        printf("2. Display Main List\n");
        printf("3. Search an Element\n");
        printf("4. Count Number of Nodes\n");
        printf("5. Concatenate with a Dummy List (100 -> 200)\n");
        printf("6. Sort the List\n");
        printf("7. Reverse the List\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insert_end(value);
                break;
            case 2:
                printf("Current List: ");
                display();
                break;
            case 3:
                search();
                break;
            case 4:
                Count_nodes();
                break;
            case 5:
                concat(head, second_list_head);
                break;
            case 6:
                sort();
                break;
            case 7:
                reverse();
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice! Choose between 1-8.\n");
        }
    }
    return 0;
}
