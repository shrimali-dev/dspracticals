// 6.1 Write a program which create binary search tree.
// 6.2 Implement recursive tree traversing methods in-order, preorder and post-order
// traversal.both sorce code
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    struct Node *left;
    struct Node *right;
};

struct Node *insert(struct Node *root, int key) {
    if (root == NULL) {
        struct Node *node = malloc(sizeof(struct Node));
        if (node == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        node->key = key;
        node->left = node->right = NULL;
        return node;
    }

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        printf("Duplicate key %d ignored\n", key);

    return root;
}

void inorder(struct Node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL)
        return;
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->key);
}

void freeTree(struct Node *root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    struct Node *root = NULL;
    int n, key;

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Invalid number\n");
        return 1;
    }

    printf("Enter %d keys: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &key) != 1) {
            printf("Invalid key\n");
            freeTree(root);
            return 1;
        }
        root = insert(root, key);
    }

    printf("\nIn-order: ");
    inorder(root);
    printf("\nPre-order: ");
    preorder(root);
    printf("\nPost-order: ");
    postorder(root);
    printf("\n");

    freeTree(root);
    return 0;
}