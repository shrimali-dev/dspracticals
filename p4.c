// 4.1 Write a program to implement following operations on the doubly linked list.
// (a) Insert a node at the front of the linked list.
// (b) Insert a node at the end of the linked list.
// (c) Delete a last node of the linked list.
// (d) Delete a node before specified position.
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node *lptr;
    struct Node *rptr;
};

struct Node *left = NULL, *right = NULL;

struct Node *createNode(int value) {
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->info = value;
    node->lptr = node->rptr = NULL;
    return node;
}

void insertFront(int value) {
    struct Node *node = createNode(value);
    if (left == NULL) {
        left = right = node;
        return;
    }
    node->rptr = left;
    left->lptr = node;
    left = node;
}

void insertEnd(int value) {
    struct Node *node = createNode(value);
    if (right == NULL) {
        left = right = node;
        return;
    }
    node->lptr = right;
    right->rptr = node;
    right = node;
}

void deleteNode(struct Node *del) {
    if (del->lptr != NULL)
        del->lptr->rptr = del->rptr;
    else
        left = del->rptr;

    if (del->rptr != NULL)
        del->rptr->lptr = del->lptr;
    else
        right = del->lptr;

    printf("%d deleted\n", del->info);
    free(del);
}

void deleteLast() {
    if (right == NULL) {
        printf("List is empty\n");
        return;
    }
    deleteNode(right);
}

/* positions start from 1 */
void deleteBefore(int pos) {
    struct Node *temp = left;
    for (int i = 1; i < pos && temp != NULL; i++)
        temp = temp->rptr;

    if (pos < 2 || temp == NULL) {
        printf("Invalid position\n");
        return;
    }
    deleteNode(temp->lptr);
}

void display() {
    if (left == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("NULL <- ");
    for (struct Node *temp = left; temp != NULL; temp = temp->rptr) {
        printf("%d", temp->info);
        if (temp->rptr != NULL)
            printf(" <-> ");
    }
    printf(" -> NULL\n");
}

int main() {
    int choice, value, pos;

    while (1) {
        printf("\n1.Insert Front 2.Insert End 3.Delete Last\n");
        printf("4.Delete Before Position 5.Display 6.Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1)
                    insertFront(value);
                break;
            case 2:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1)
                    insertEnd(value);
                break;
            case 3:
                deleteLast();
                break;
            case 4:
                printf("Enter position: ");
                if (scanf("%d", &pos) == 1)
                    deleteBefore(pos);
                break;
            case 5:
                display();
                break;
            case 6:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
