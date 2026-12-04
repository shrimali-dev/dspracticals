// q1.2  Implement a program for stack that performs following operations using array.
//(a) PUSH (b) POP (c) PEEP (d) CHANGE (e) DISPLAY
#include <stdio.h>

#define MAX 100

int stack[MAX];
int top = -1;

void push(int value) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = value;
    printf("%d pushed\n", value);
}

void pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return;
    }
    printf("%d popped\n", stack[top--]);
}

/* position 1 = top element */
void peep(int pos) {
    if (pos < 1 || pos > top + 1) {
        printf("Invalid position\n");
        return;
    }
    printf("Element at position %d: %d\n", pos, stack[top - pos + 1]);
}

void change(int pos, int value) {
    if (pos < 1 || pos > top + 1) {
        printf("Invalid position\n");
        return;
    }
    stack[top - pos + 1] = value;
    printf("Element changed\n");
}

void display() {
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom):\n");
    for (int i = top; i >= 0; i--)
        printf("%d\n", stack[i]);
}

int main() {
    int choice, value, pos;

    while (1) {
        printf("\n1.PUSH 2.POP 3.PEEP 4.CHANGE 5.DISPLAY 6.EXIT\n");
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
                printf("Enter position from top: ");
                if (scanf("%d", &pos) == 1)
                    peep(pos);
                break;
            case 4:
                printf("Enter position from top and new value: ");
                if (scanf("%d %d", &pos, &value) == 2)
                    change(pos, value);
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
//q1.3 Implement a program to convert infix notation to postfix notation using stack.
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int main() {
    char infix[MAX], postfix[MAX];
    int j = 0;

    printf("Enter infix expression: ");
    if (fgets(infix, MAX, stdin) == NULL)
        return 1;
    infix[strcspn(infix, "\n")] = '\0';

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isspace((unsigned char)c)) {
            continue;
        } else if (isalnum((unsigned char)c)) {
            postfix[j++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();
            if (top == -1) {
                printf("Invalid expression: mismatched parentheses\n");
                return 1;
            }
            pop();
        } else if (precedence(c) > 0) {
            /* ^ is right associative */
            while (top != -1 &&
                   (precedence(stack[top]) > precedence(c) ||
                    (precedence(stack[top]) == precedence(c) && c != '^')))
                postfix[j++] = pop();
            push(c);
        } else {
            printf("Invalid character: %c\n", c);
            return 1;
        }
    }

    while (top != -1) {
        if (stack[top] == '(') {
            printf("Invalid expression: mismatched parentheses\n");
            return 1;
        }
        postfix[j++] = pop();
    }
    postfix[j] = '\0';

    printf("Postfix expression: %s\n", postfix);
    return 0;
}
//1.4 Write a program to implement Tower of Hanoi problem.
#include <stdio.h>

void hanoi(int n, char source, char auxiliary, char destination) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", source, destination);
        return;
    }
    hanoi(n - 1, source, destination, auxiliary);
    printf("Move disk %d from %c to %c\n", n, source, destination);
    hanoi(n - 1, auxiliary, source, destination);
}

int main() {
    int n;

    printf("Enter number of disks: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        printf("Enter a number from 1 to 20\n");
        return 1;
    }

    hanoi(n, 'A', 'B', 'C');
    printf("Total moves: %d\n", (1 << n) - 1);
    return 0;
}
