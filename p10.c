// 10.1 Write a program to create hash table and handle the collision using linear probing.
#include <stdio.h>

#define SIZE 10

int table[SIZE];
int used[SIZE];

int hashFunction(int key) {
    return ((key % SIZE) + SIZE) % SIZE;
}

void insert(int key) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (!used[pos]) {
            table[pos] = key;
            used[pos] = 1;
            printf("%d inserted at index %d\n", key, pos);
            return;
        }
        printf("Collision at index %d\n", pos);
    }
    printf("Hash table is full\n");
}

void display() {
    printf("\nIndex\tKey\n");
    for (int i = 0; i < SIZE; i++) {
        if (used[i])
            printf("%d\t%d\n", i, table[i]);
        else
            printf("%d\t-\n", i);
    }
}

int main() {
    int n, key;

    printf("Enter number of keys (max %d): ", SIZE);
    if (scanf("%d", &n) != 1 || n < 1 || n > SIZE) {
        printf("Invalid number\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter key %d: ", i + 1);
        if (scanf("%d", &key) != 1) {
            printf("Invalid key\n");
            return 1;
        }
        insert(key);
    }

    display();
    return 0;
}
// 10.2 Write a program to demonstrate the file primitives such as fopen, fclose, fprintf.
#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp;
    char name[50], line[100];
    int roll;

    printf("Enter name: ");
    if (fgets(name, sizeof(name), stdin) == NULL)
        return 1;
    name[strcspn(name, "\n")] = '\0';

    printf("Enter roll number: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number\n");
        return 1;
    }

    /* write to file */
    fp = fopen("student.txt", "w");
    if (fp == NULL) {
        printf("Could not open file\n");
        return 1;
    }
    fprintf(fp, "Name: %s\nRoll No: %d\n", name, roll);
    fclose(fp);
    printf("Data written to student.txt\n");

    /* read from file */
    fp = fopen("student.txt", "r");
    if (fp == NULL) {
        printf("Could not open file\n");
        return 1;
    }
    printf("\nFile contents:\n");
    while (fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);
    fclose(fp);

    return 0;
}
