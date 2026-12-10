#include <stdio.h>

#define MAX_PRODUCTS 20

struct Product
{
    int id;
    char name[30];
    float price;
    int quantity;
    char expiryDate[15];
};

struct Product products[MAX_PRODUCTS] =
{
    {1, "Chocolate Cake", 450.00, 10, "05-09-2026"},
    {2, "Black Forest Cake", 500.00, 8, "04-09-2026"},
    {3, "Bread", 50.00, 20, "07-09-2026"},
    {4, "Cookies", 120.00, 15, "10-09-2026"},
    {5, "Donut", 60.00, 12, "03-09-2026"}
};

int productCount = 5;

/* Display all products */
void displayProducts()
{
    printf("\n===============================================================\n");
    printf("                    AVAILABLE BAKERY PRODUCTS\n");
    printf("===============================================================\n");

    printf("ID   Product Name              Price       Qty    Expiry Date\n");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < productCount; i++)
    {
        printf("%-4d %-25s Rs. %-8.2f %-6d %s\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity,
               products[i].expiryDate);
    }

    printf("===============================================================\n");
}

/* Add a new product */
void addProduct()
{
    if (productCount >= MAX_PRODUCTS)
    {
        printf("\nProduct storage is full!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &products[productCount].id);

    printf("Enter Product Name: ");
    scanf(" %[^\n]", products[productCount].name);

    printf("Enter Price: ");
    scanf("%f", &products[productCount].price);

    printf("Enter Quantity: ");
    scanf("%d", &products[productCount].quantity);

    printf("Enter Expiry Date (DD-MM-YYYY): ");
    scanf("%14s", products[productCount].expiryDate);

    productCount++;

    printf("\nProduct added successfully!\n");
}

/* Search a product */
void searchProduct()
{
    int id;
    int found = 0;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            printf("\n====================================\n");
            printf("             PRODUCT FOUND\n");
            printf("====================================\n");

            printf("ID       : %d\n", products[i].id);
            printf("Name     : %s\n", products[i].name);
            printf("Price    : Rs. %.2f\n", products[i].price);
            printf("Quantity : %d\n", products[i].quantity);
            printf("Expiry   : %s\n", products[i].expiryDate);

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nProduct not found!\n");
    }
}

/* Update product */
void updateProduct()
{
    int id;
    int found = 0;

    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            printf("\nEnter New Price: ");
            scanf("%f", &products[i].price);

            printf("Enter New Quantity: ");
            scanf("%d", &products[i].quantity);

            printf("Enter New Expiry Date: ");
            scanf("%14s", products[i].expiryDate);

            printf("\nProduct updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nProduct not found!\n");
    }
}

/* Delete product */
void deleteProduct()
{
    int id;
    int found = 0;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            for (int j = i; j < productCount - 1; j++)
            {
                products[j] = products[j + 1];
            }

            productCount--;

            printf("\nProduct deleted successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nProduct not found!\n");
    }
}

/* Check expiry dates */
void checkExpiry()
{
    printf("\n===============================================================\n");
    printf("                    EXPIRY DATE INFORMATION\n");
    printf("===============================================================\n");

    for (int i = 0; i < productCount; i++)
    {
        printf("Product: %-25s Expiry: %s\n",
               products[i].name,
               products[i].expiryDate);
    }

    printf("===============================================================\n");
}

/* Main function */
int main()
{
    int choice;

    printf("===============================================================\n");
    printf("              BAKERY ORDER MANAGEMENT SYSTEM\n");
    printf("                       ARRAY MODULE\n");
    printf("===============================================================\n");

    do
    {
        printf("\n1. View Products");
        printf("\n2. Add Product");
        printf("\n3. Search Product");
        printf("\n4. Update Product");
        printf("\n5. Delete Product");
        printf("\n6. Check Expiry Dates");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayProducts();
                break;

            case 2:
                addProduct();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                checkExpiry();
                break;

            case 7:
                printf("\nThank you!\n");
                break;

            default:
                printf("\nInvalid choice! Please enter 1-7.\n");
        }

    } while (choice != 7);

    return 0;
}