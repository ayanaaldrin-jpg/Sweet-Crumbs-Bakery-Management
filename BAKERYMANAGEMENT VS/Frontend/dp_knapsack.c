#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_CAP   50

struct Product {
    int id;
    char name[30];
    int value;
    int weight;
};

int max(int a, int b) { return (a > b) ? a : b; }

void knapsack01(struct Product products[], int n, int capacity) {
    int dp[MAX_ITEMS + 1][MAX_CAP + 1];
    int i, w;

    /* Build DP table bottom-up */
    for (i = 0; i <= n; i++) {
        for (w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0) {
                dp[i][w] = 0;
            } else if (products[i-1].weight <= w) {
                dp[i][w] = max(
                    products[i-1].value + dp[i-1][w - products[i-1].weight],
                    dp[i-1][w]
                );
            } else {
                dp[i][w] = dp[i-1][w];
            }
        }
    }

    printf("\n========================================\n");
    printf("     0/1 KNAPSACK (DYNAMIC PROGRAMMING)\n");
    printf("========================================\n");
    printf("Bag Capacity: %d units\n\n", capacity);

    /* Trace back to find which items were selected */
    int selected[MAX_ITEMS] = {0};
    int result = dp[n][capacity];
    w = capacity;

    for (i = n; i > 0 && result > 0; i--) {
        if (result != dp[i-1][w]) {
            selected[i-1] = 1;
            result -= products[i-1].value;
            w      -= products[i-1].weight;
        }
    }

    printf("Selected Products:\n");
    printf("%-20s %-10s %-10s\n", "Product", "Value", "Weight");
    printf("----------------------------------------\n");
    for (i = 0; i < n; i++) {
        if (selected[i]) {
            printf("%-20s Rs.%-8d %-10d\n",
                   products[i].name, products[i].value, products[i].weight);
        }
    }

    printf("----------------------------------------\n");
    printf("Maximum Total Value: Rs. %d\n", dp[n][capacity]);
    printf("========================================\n");
}

int main() {
    struct Product products[] = {
        {1, "Chocolate Cake",    450, 2},
        {2, "Black Forest Cake", 500, 3},
        {3, "Bread",              50, 1},
        {4, "Cookies",           120, 2},
        {5, "Mysore Pak",        250, 3}
    };
    int n = 5;
    int capacity = 6;

    printf("\n=== SWEET CRUMBS BAKERY ===\n");
    printf("Dynamic Programming: 0/1 Knapsack\n");
    printf("Goal: Pick products (each item taken or not)\n");

    knapsack01(products, n, capacity);

    return 0;
}