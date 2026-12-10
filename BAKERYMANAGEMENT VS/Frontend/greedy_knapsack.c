#include <stdio.h>
#include <stdlib.h>

struct Product {
    int id;
    char name[30];
    float price;       // value
    float weight;      // kg
    float ratio;       // value/weight
    float fraction;    // how much of this item we take
};

/* Compare by ratio descending — used for greedy sort */
int compareRatio(const void *a, const void *b) {
    struct Product *p1 = (struct Product *)a;
    struct Product *p2 = (struct Product *)b;
    if (p2->ratio > p1->ratio) return 1;
    if (p2->ratio < p1->ratio) return -1;
    return 0;
}

void fractionalKnapsack(struct Product products[], int n, float capacity) {
    int i;

    /* Compute value/weight ratio for each product */
    for (i = 0; i < n; i++) {
        products[i].ratio  = products[i].price / products[i].weight;
        products[i].fraction = 0.0;
    }

    /* Sort by ratio descending (GREEDY step) */
    qsort(products, n, sizeof(struct Product), compareRatio);

    float remaining = capacity;
    float totalValue = 0.0;

    for (i = 0; i < n; i++) {
        if (remaining >= products[i].weight) {
            /* Take whole product */
            products[i].fraction = 1.0;
            totalValue += products[i].price;
            remaining  -= products[i].weight;
        } else {
            /* Take fraction of this product */
            products[i].fraction = remaining / products[i].weight;
            totalValue += products[i].price * products[i].fraction;
            remaining   = 0;
            break;
        }
    }

    printf("\n========================================\n");
    printf("     FRACTIONAL KNAPSACK (GREEDY)\n");
    printf("========================================\n");
    printf("Bag Capacity: %.2f kg\n\n", capacity);
    printf("%-20s %-10s %-10s %-12s\n",
           "Product", "Price", "Weight", "Taken");
    printf("----------------------------------------\n");

    for (i = 0; i < n; i++) {
        if (products[i].fraction > 0) {
            printf("%-20s Rs.%-8.2f %-9.2f %.0f%%\n",
                   products[i].name,
                   products[i].price,
                   products[i].weight,
                   products[i].fraction * 100);
        }
    }

    printf("----------------------------------------\n");
    printf("Total Value Loaded: Rs. %.2f\n", totalValue);
    printf("========================================\n");
}

int main() {
    struct Product products[] = {
        {1, "Chocolate Cake",    450.0, 2.0, 0, 0},
        {2, "Black Forest Cake", 500.0, 3.0, 0, 0},
        {3, "Bread",              50.0, 1.0, 0, 0},
        {4, "Cookies",           120.0, 1.5, 0, 0},
        {5, "Mysore Pak",        250.0, 2.5, 0, 0}
    };
    int n = 5;
    float capacity = 6.0;

    printf("\n=== SWEET CRUMBS BAKERY ===\n");
    printf("Greedy: Fractional Knapsack\n");
    printf("Goal: Maximize value with limited bag weight\n");

    fractionalKnapsack(products, n, capacity);

    return 0;
}