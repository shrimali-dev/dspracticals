// 8.1 Write a program to implement Linear Search.
#include <stdio.h>

#define MAX 100

int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}

int main() {
    int arr[MAX], n, key;

    printf("Enter number of elements (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid size\n");
        return 1;
    }

    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid element\n");
            return 1;
        }
    }

    printf("Enter element to search: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid element\n");
        return 1;
    }

    int index = linearSearch(arr, n, key);
    if (index != -1)
        printf("%d found at position %d\n", key, index + 1);
    else
        printf("%d not found\n", key);

    return 0;
}
// 8.2 Write a program to implement Binary Search.
#include <stdio.h>

#define MAX 100

int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key)
            return mid;
        if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main() {
    int arr[MAX], n, key;

    printf("Enter number of elements (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid size\n");
        return 1;
    }

    printf("Enter %d elements in ascending order: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid element\n");
            return 1;
        }
        if (i > 0 && arr[i] < arr[i - 1]) {
            printf("Elements must be in ascending order\n");
            return 1;
        }
    }

    printf("Enter element to search: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid element\n");
        return 1;
    }

    int index = binarySearch(arr, n, key);
    if (index != -1)
        printf("%d found at position %d\n", key, index + 1);
    else
        printf("%d not found\n", key);

    return 0;
}