// 5.1 Write a program to implement following operations on the circular linked list.
// (a) Insert a node at the end of the linked list.
// (b) Insert a node before specified position.
// (c) Delete a first node of the linked list.
// (d) Delete a node after specified position.
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node *next;
};

/* last->next is the first node */
struct Node *last = NULL;

struct Node *createNode(int value) {
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->info = value;
    node->next = node;
    return node;
}

int count() {
    if (last == NULL)
        return 0;
    int n = 0;
    struct Node *temp = last;
    do {
        n++;
        temp = temp->next;
    } while (temp != last);
    return n;
}

void insertEnd(int value) {
    struct Node *node = createNode(value);
    if (last != NULL) {
        node->next = last->next;
        last->next = node;
    }
    last = node;
}

/* positions start from 1 */
void insertBefore(int pos, int value) {
    if (pos < 1 || pos > count()) {
        printf("Invalid position\n");
        return;
    }
    struct Node *prev = last;
    for (int i = 1; i < pos; i++)
        prev = prev->next;

    struct Node *node = createNode(value);
    node->next = prev->next;
    prev->next = node;
}

void deleteFirst() {
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *first = last->next;
    printf("%d deleted\n", first->info);
    if (first == last)
        last = NULL;
    else
        last->next = first->next;
    free(first);
}

/* the node after the last position is the first node */
void deleteAfter(int pos) {
    int n = count();
    if (n < 2 || pos < 1 || pos > n) {
        printf("Deletion not possible\n");
        return;
    }
    struct Node *prev = last->next;
    for (int i = 1; i < pos; i++)
        prev = prev->next;

    struct Node *del = prev->next;
    prev->next = del->next;
    if (del == last)
        last = prev;
    printf("%d deleted\n", del->info);
    free(del);
}

void display() {
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = last->next;
    do {
        printf("%d -> ", temp->info);
        temp = temp->next;
    } while (temp != last->next);
    printf("(back to first)\n");
}

int main() {
    int choice, value, pos;

    while (1) {
        printf("\n1.Insert End 2.Insert Before Position 3.Delete First\n");
        printf("4.Delete After Position 5.Display 6.Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1)
                    insertEnd(value);
                break;
            case 2:
                printf("Enter position and value: ");
                if (scanf("%d %d", &pos, &value) == 2)
                    insertBefore(pos, value);
                break;
            case 3:
                deleteFirst();
                break;
            case 4:
                printf("Enter position: ");
                if (scanf("%d", &pos) == 1)
                    deleteAfter(pos);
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