//q1 To write a program that demonstrates the concept of Call by Value and Call by Reference.
#include <stdio.h>

void swapByValue(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    printf("Inside swapByValue: a = %d, b = %d\n", a, b);
}

void swapByReference(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    printf("Inside swapByReference: a = %d, b = %d\n", *a, *b);
}

int main() {
    int x, y;

    printf("Enter two numbers: ");
    scanf("%d %d", &x, &y);

    printf("\n--- Call by Value ---\n");
    printf("Before: x = %d, y = %d\n", x, y);
    swapByValue(x, y);
    printf("After: x = %d, y = %d\n", x, y);

    printf("\n--- Call by Reference ---\n");
    printf("Before: x = %d, y = %d\n", x, y);
    swapByReference(&x, &y);
    printf("After: x = %d, y = %d\n", x, y);

    return 0;
}
// q2  Write a program to perform addition, subtraction, and multiplication of matrices using arrays.
#include <stdio.h>

#define MAX 10

void readMatrix(int m[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            scanf("%d", &m[i][j]);
}

void printMatrix(int m[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%d\t", m[i][j]);
        printf("\n");
    }
}

int main() {
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int r1, c1, r2, c2;

    printf("Enter rows and columns of Matrix A (max 10): ");
    scanf("%d %d", &r1, &c1);
    printf("Enter rows and columns of Matrix B (max 10): ");
    scanf("%d %d", &r2, &c2);

    if (r1 < 1 || r1 > MAX || c1 < 1 || c1 > MAX ||
        r2 < 1 || r2 > MAX || c2 < 1 || c2 > MAX) {
        printf("Invalid matrix size.\n");
        return 1;
    }

    printf("Enter elements of Matrix A:\n");
    readMatrix(A, r1, c1);
    printf("Enter elements of Matrix B:\n");
    readMatrix(B, r2, c2);

    if (r1 == r2 && c1 == c2) {
        for (int i = 0; i < r1; i++)
            for (int j = 0; j < c1; j++)
                C[i][j] = A[i][j] + B[i][j];
        printf("\nAddition:\n");
        printMatrix(C, r1, c1);

        for (int i = 0; i < r1; i++)
            for (int j = 0; j < c1; j++)
                C[i][j] = A[i][j] - B[i][j];
        printf("\nSubtraction:\n");
        printMatrix(C, r1, c1);
    } else {
        printf("\nAddition and subtraction not possible.\n");
    }

    if (c1 == r2) {
        for (int i = 0; i < r1; i++) {
            for (int j = 0; j < c2; j++) {
                C[i][j] = 0;
                for (int k = 0; k < c1; k++)
                    C[i][j] += A[i][k] * B[k][j];
            }
        }
        printf("\nMultiplication:\n");
        printMatrix(C, r1, c2);
    } else {
        printf("\nMultiplication not possible.\n");
    }

    return 0;
}
