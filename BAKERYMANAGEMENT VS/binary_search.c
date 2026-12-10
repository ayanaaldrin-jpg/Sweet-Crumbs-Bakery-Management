#include <stdio.h>

struct Product {
    int productId;
    char productName[50];
    float price;
};

int binarySearch(struct Product products[], int n, int searchId) {

    int low = 0;
    int high = n - 1;

    while (low <= high) {

        int mid = (low + high) / 2;

        if (products[mid].productId == searchId) {
            return mid;
        }
        else if (products[mid].productId < searchId) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {

    /* Product IDs must be sorted */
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
    printf("        BINARY SEARCH\n");
    printf("====================================\n");

    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    int result = binarySearch(products, n, searchId);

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