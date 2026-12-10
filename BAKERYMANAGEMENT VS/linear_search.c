#include <stdio.h>

struct Product {
    int productId;
    char productName[50];
    float price;
};

int linearSearch(struct Product products[], int n, int searchId) {

    for (int i = 0; i < n; i++) {

        if (products[i].productId == searchId) {
            return i;
        }
    }

    return -1;
}

int main() {

    struct Product products[] = {
        {1, "Chocolate Cake", 450},
        {2, "Black Forest Cake", 500},
        {3, "Bread", 50},
        {4, "Cookies", 120},
        {5, "Donut", 60},
        {6, "Croissant", 80},
        {7, "Muffin", 70}
    };

    int n = 7;
    int searchId;

    printf("\n====================================\n");
    printf("     SWEET CRUMBS BAKERY\n");
    printf("        LINEAR SEARCH\n");
    printf("====================================\n");

    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    int result = linearSearch(products, n, searchId);

    if (result != -1) {
        printf("\nProduct Found!\n");
        printf("Product ID   : %d\n", products[result].productId);
        printf("Product Name : %s\n", products[result].productName);
        printf("Price        : %.2f\n", products[result].price);
    }
    else {
        printf("\nProduct not found.\n");
    }

    return 0;
}