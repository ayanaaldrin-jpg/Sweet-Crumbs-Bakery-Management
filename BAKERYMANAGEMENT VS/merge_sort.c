#include <stdio.h>

struct Product {
    int productId;
    char productName[50];
    float price;
};

void merge(struct Product products[], int low, int mid, int high) {

    int i = low;
    int j = mid + 1;
    int k = 0;

    struct Product temp[20];

    while (i <= mid && j <= high) {

        if (products[i].price < products[j].price) {
            temp[k] = products[i];
            i++;
        }
        else {
            temp[k] = products[j];
            j++;
        }

        k++;
    }

    while (i <= mid) {
        temp[k] = products[i];
        i++;
        k++;
    }

    while (j <= high) {
        temp[k] = products[j];
        j++;
        k++;
    }

    for (i = low, k = 0; i <= high; i++, k++) {
        products[i] = temp[k];
    }
}

void mergeSort(struct Product products[], int low, int high) {

    if (low < high) {

        int mid = (low + high) / 2;

        mergeSort(products, low, mid);
        mergeSort(products, mid + 1, high);

        merge(products, low, mid, high);
    }
}

void displayProducts(struct Product products[], int n) {

    printf("\nProduct ID\tProduct Name\t\tPrice\n");
    printf("---------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t\t%-20s %.2f\n",
               products[i].productId,
               products[i].productName,
               products[i].price);
    }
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

    printf("\n====================================\n");
    printf("       SWEET CRUMBS BAKERY\n");
    printf("           MERGE SORT\n");
    printf("====================================\n");

    printf("\nProducts Before Sorting:");
    displayProducts(products, n);

    mergeSort(products, 0, n - 1);

    printf("\nProducts After Sorting by Price:");
    displayProducts(products, n);

    return 0;
}