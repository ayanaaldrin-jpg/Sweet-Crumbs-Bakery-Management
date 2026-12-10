#include <stdio.h>
#include <stdlib.h>

struct Node {
    int productId;
    char productName[50];
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int id, char name[]) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->productId = id;

    int i = 0;
    while (name[i] != '\0') {
        newNode->productName[i] = name[i];
        i++;
    }
    newNode->productName[i] = '\0';

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

/* Inorder: Left -> Root -> Right */
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);

        printf("%d - %s\n",
               root->productId,
               root->productName);

        inorder(root->right);
    }
}

/* Preorder: Root -> Left -> Right */
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d - %s\n",
               root->productId,
               root->productName);

        preorder(root->left);
        preorder(root->right);
    }
}

/* Postorder: Left -> Right -> Root */
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);

        printf("%d - %s\n",
               root->productId,
               root->productName);
    }
}

int main() {

    struct Node* root;

    /*
             Chocolate Cake
                    1
                  /   \
                 2     3
                / \   / \
               4   5 6   7
    */

    root = createNode(1, "Chocolate Cake");

    root->left = createNode(2, "Black Forest Cake");
    root->right = createNode(3, "Bread");

    root->left->left = createNode(4, "Cookies");
    root->left->right = createNode(5, "Donut");

    root->right->left = createNode(6, "Croissant");
    root->right->right = createNode(7, "Muffin");

    printf("\n====================================\n");
    printf(" SWEET CRUMBS BAKERY\n");
    printf(" BINARY TREE AND TREE TRAVERSALS\n");
    printf("====================================\n");

    printf("\nINORDER TRAVERSAL\n");
    printf("-----------------\n");
    inorder(root);

    printf("\nPREORDER TRAVERSAL\n");
    printf("------------------\n");
    preorder(root);

    printf("\nPOSTORDER TRAVERSAL\n");
    printf("-------------------\n");
    postorder(root);

    return 0;
}