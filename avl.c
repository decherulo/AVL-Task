#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data, height;
    struct Node *left, *right;
};

int height(struct Node *n) {
    return n ? n->height : 0;
}

void updateHeight(struct Node *n) {
    int l = height(n->left), r = height(n->right);
    n->height = 1 + (l > r ? l : r);
}

struct Node *rotateRight(struct Node *y) {
    struct Node *x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

struct Node *rotateLeft(struct Node *x) {
    struct Node *y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

struct Node *insert(struct Node *root, int value) {
    if (root == NULL) {
        struct Node *n = malloc(sizeof(struct Node));
        if (n == NULL) exit(1);
        n->data = value;
        n->height = 1;
        n->left = n->right = NULL;
        return n;
    }

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        return root;   /* no duplicates */

    updateHeight(root);
    int balance = height(root->left) - height(root->right);

    if (balance > 1) {   /* left side too tall */
        printf("Imbalance at %d, fixing\n", root->data);
        if (value > root->left->data)   /* Left Right */
            root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (balance < -1) {  /* right side too tall */
        printf("Imbalance at %d, fixing\n", root->data);
        if (value < root->right->data)  /* Right Left */
            root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

/* prints the tree sideways: root on the left */
void printTree(struct Node *root, int space) {
    if (root == NULL) return;
    printTree(root->right, space + 6);
    printf("%*s%d\n", space, "", root->data);
    printTree(root->left, space + 6);
}

int main(void) {
    struct Node *root = NULL;
    int value;

    printf("Enter numbers to insert (-1 to stop):\n");
    while (scanf("%d", &value) == 1 && value != -1) {
        root = insert(root, value);
        printTree(root, 0);
        printf("----------\n");
    }
    return 0;
}
