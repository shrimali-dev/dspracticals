//3.1 Write a menu driven program to implement following operations on the singly
//linked
//list.
// (a) Insert a node at the front of the linked list.
// (b) Insert a node at the end of the linked list.
// (c) Insert a node such that linked list is in ascending order.(According to INFO field)
// (d) Delete a first node of the linked list.
// (e) Delete a node before specified position.
// (f) Delete a node after specified position.
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node *next;
};

struct Node *head = NULL;

struct Node *createNode(int value) {
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->info = value;
    node->next = NULL;
    return node;
}

void insertFront(int value) {
    struct Node *node = createNode(value);
    node->next = head;
    head = node;
}

void insertEnd(int value) {
    struct Node *node = createNode(value);
    if (head == NULL) {
        head = node;
        return;
    }
    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = node;
}

/* assumes the existing list is already in ascending order */
void insertOrdered(int value) {
    if (head == NULL || value <= head->info) {
        insertFront(value);
        return;
    }
    struct Node *temp = head;
    while (temp->next != NULL && temp->next->info < value)
        temp = temp->next;
    struct Node *node = createNode(value);
    node->next = temp->next;
    temp->next = node;
}

int count() {
    int n = 0;
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        n++;
    return n;
}

/* positions start from 1 */
void deleteAt(int pos) {
    struct Node *del;
    if (pos == 1) {
        del = head;
        head = head->next;
    } else {
        struct Node *prev = head;
        for (int i = 1; i < pos - 1; i++)
            prev = prev->next;
        del = prev->next;
        prev->next = del->next;
    }
    printf("%d deleted\n", del->info);
    free(del);
}

void deleteFirst() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    deleteAt(1);
}

void deleteBefore(int pos) {
    if (pos < 2 || pos > count()) {
        printf("Invalid position\n");
        return;
    }
    deleteAt(pos - 1);
}

void deleteAfter(int pos) {
    if (pos < 1 || pos >= count()) {
        printf("Invalid position\n");
        return;
    }
    deleteAt(pos + 1);
}

void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        printf("%d -> ", temp->info);
    printf("NULL\n");
}

int main() {
    int choice, value, pos;

    while (1) {
        printf("\n1.Insert Front 2.Insert End 3.Insert Ordered\n");
        printf("4.Delete First 5.Delete Before 6.Delete After\n");
        printf("7.Display 8.Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
            case 2:
            case 3:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1)
                    break;
                if (choice == 1) insertFront(value);
                else if (choice == 2) insertEnd(value);
                else insertOrdered(value);
                break;
            case 4:
                deleteFirst();
                break;
            case 5:
            case 6:
                printf("Enter position: ");
                if (scanf("%d", &pos) != 1)
                    break;
                if (choice == 5) deleteBefore(pos);
                else deleteAfter(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
//3.2 Write a program to implement stack using linked list
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *top = NULL;

void push(int value) {
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Stack Overflow\n");
        return;
    }
    node->data = value;
    node->next = top;
    top = node;
    printf("%d pushed\n", value);
}

void pop() {
    if (top == NULL) {
        printf("Stack Underflow\n");
        return;
    }
    struct Node *temp = top;
    printf("%d popped\n", temp->data);
    top = top->next;
    free(temp);
}

void display() {
    if (top == NULL) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom): ");
    for (struct Node *temp = top; temp != NULL; temp = temp->next)
        printf("%d ", temp->data);
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n1.PUSH 2.POP 3.DISPLAY 4.EXIT\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1)
                    push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
//3.3 Write a program to implement queue using linked list.
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *front = NULL, *rear = NULL;

void insert(int value) {
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Queue Overflow\n");
        return;
    }
    node->data = value;
    node->next = NULL;
    if (rear == NULL) {
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
    printf("%d inserted\n", value);
}

void deleteElement() {
    if (front == NULL) {
        printf("Queue Underflow\n");
        return;
    }
    struct Node *temp = front;
    printf("%d deleted\n", temp->data);
    front = front->next;
    if (front == NULL)
        rear = NULL;
    free(temp);
}

void display() {
    if (front == NULL) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (struct Node *temp = front; temp != NULL; temp = temp->next)
        printf("%d ", temp->data);
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n1.INSERT 2.DELETE 3.DISPLAY 4.EXIT\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1)
                    insert(value);
                break;
            case 2:
                deleteElement();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}