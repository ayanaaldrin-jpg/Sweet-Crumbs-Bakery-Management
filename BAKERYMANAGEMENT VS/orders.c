#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 20
#define MAX_CANCELLED 50
#define MAX_DELIVERY 50

/* ================= PRODUCT STRUCTURE ================= */

struct Product
{
    int id;
    char name[50];
    float price;
    int quantity;
    char expiryDate[15];
};

struct Product products[MAX_PRODUCTS] =
{
    {1, "Chocolate Cake", 450.00, 10, "2026-09-10"},
    {2, "Black Forest Cake", 500.00, 8, "2026-09-08"},
    {3, "Bread", 50.00, 20, "2026-09-05"},
    {4, "Cookies", 120.00, 15, "2026-10-15"},
    {5, "Donut", 60.00, 12, "2026-09-03"}
};

int productCount = 5;


/* ================= ORDER STRUCTURE ================= */

struct Order
{
    int orderId;
    char customerName[50];
    int productId;
    char productName[50];
    int quantity;
    float total;
    char status[30];
    struct Order *next;
};

struct Order *head = NULL;

int nextOrderId = 1001;


/* ================= CANCELLED ORDER ================= */

struct CancelledOrder
{
    int orderId;
    char customerName[50];
    char productName[50];
};

struct CancelledOrder cancelledOrders[MAX_CANCELLED];
int cancelledCount = 0;


/* ================= DELIVERY ================= */

struct DeliveryOrder
{
    int orderId;
    char customerName[50];
    char productName[50];
    char status[30];
};

struct DeliveryOrder deliveryOrders[MAX_DELIVERY];
int deliveryCount = 0;


/* ================= DISPLAY PRODUCTS ================= */

void displayProducts()
{
    int i;

    printf("\n=======================================================================\n");
    printf("                         AVAILABLE BAKERY PRODUCTS\n");
    printf("=======================================================================\n");

    if (productCount == 0)
    {
        printf("No products available.\n");
        return;
    }

    printf("%-5s %-25s %-12s %-10s %-15s\n",
           "ID", "Product Name", "Price", "Quantity", "Expiry Date");

    printf("-----------------------------------------------------------------------\n");

    for (i = 0; i < productCount; i++)
    {
        printf("%-5d %-25s Rs. %-8.2f %-10d %-15s\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity,
               products[i].expiryDate);
    }
}


/* ================= ADD PRODUCT ================= */

void addProduct()
{
    if (productCount >= MAX_PRODUCTS)
    {
        printf("\nProduct limit reached!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &products[productCount].id);

    printf("Enter Product Name: ");
    scanf(" %[^\n]", products[productCount].name);

    printf("Enter Product Price: ");
    scanf("%f", &products[productCount].price);

    printf("Enter Product Quantity: ");
    scanf("%d", &products[productCount].quantity);

    printf("Enter Expiry Date (YYYY-MM-DD): ");
    scanf("%s", products[productCount].expiryDate);

    productCount++;

    printf("\nProduct added successfully!\n");
}


/* ================= REMOVE PRODUCT ================= */

void removeProduct()
{
    int id;
    int i;
    int found = 0;

    if (productCount == 0)
    {
        printf("\nNo products available to remove.\n");
        return;
    }

    displayProducts();

    printf("\nEnter Product ID to remove: ");
    scanf("%d", &id);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            found = 1;

            for (int j = i; j < productCount - 1; j++)
            {
                products[j] = products[j + 1];
            }

            productCount--;

            printf("\nProduct removed successfully!\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct ID not found!\n");
    }
}


/* ================= UPDATE PRODUCT ================= */

void updateProduct()
{
    int id;
    int found = 0;

    displayProducts();

    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            found = 1;

            printf("\nEnter New Product Name: ");
            scanf(" %[^\n]", products[i].name);

            printf("Enter New Price: ");
            scanf("%f", &products[i].price);

            printf("Enter New Quantity: ");
            scanf("%d", &products[i].quantity);

            printf("Enter New Expiry Date (YYYY-MM-DD): ");
            scanf("%s", products[i].expiryDate);

            printf("\nProduct updated successfully!\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct ID not found!\n");
    }
}


/* ================= CHECK EXPIRY ================= */

void checkExpiry()
{
    printf("\n=======================================================================\n");
    printf("                         PRODUCT EXPIRY DETAILS\n");
    printf("=======================================================================\n");

    for (int i = 0; i < productCount; i++)
    {
        printf("Product: %-25s Expiry Date: %s\n",
               products[i].name,
               products[i].expiryDate);
    }
}


/* ================= PLACE ORDER ================= */

void placeOrder()
{
    int productChoice;
    int quantity;
    int productIndex = -1;
    char customerName[50];

    if (productCount == 0)
    {
        printf("\nNo products available for ordering.\n");
        return;
    }

    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", customerName);

    displayProducts();

    printf("\nSelect Product ID: ");
    scanf("%d", &productChoice);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == productChoice)
        {
            productIndex = i;
            break;
        }
    }

    if (productIndex == -1)
    {
        printf("\nInvalid Product ID!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0)
    {
        printf("\nInvalid quantity!\n");
        return;
    }

    if (quantity > products[productIndex].quantity)
    {
        printf("\nOnly %d item(s) available.\n",
               products[productIndex].quantity);
        return;
    }

    struct Order *newOrder;

    newOrder = (struct Order *)malloc(sizeof(struct Order));

    if (newOrder == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    newOrder->orderId = nextOrderId++;

    strcpy(newOrder->customerName, customerName);

    newOrder->productId = products[productIndex].id;

    strcpy(newOrder->productName, products[productIndex].name);

    newOrder->quantity = quantity;

    newOrder->total =
        products[productIndex].price * quantity;

    strcpy(newOrder->status, "Pending");

    newOrder->next = NULL;


    if (head == NULL)
    {
        head = newOrder;
    }
    else
    {
        struct Order *temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newOrder;
    }


    products[productIndex].quantity -= quantity;


    if (deliveryCount < MAX_DELIVERY)
    {
        deliveryOrders[deliveryCount].orderId =
            newOrder->orderId;

        strcpy(deliveryOrders[deliveryCount].customerName,
               newOrder->customerName);

        strcpy(deliveryOrders[deliveryCount].productName,
               newOrder->productName);

        strcpy(deliveryOrders[deliveryCount].status,
               "Pending");

        deliveryCount++;
    }


    printf("\n=======================================================================\n");
    printf("                           ORDER CONFIRMED\n");
    printf("=======================================================================\n");

    printf("Order ID : %d\n", newOrder->orderId);
    printf("Customer : %s\n", newOrder->customerName);
    printf("Product  : %s\n", newOrder->productName);
    printf("Quantity : %d\n", newOrder->quantity);
    printf("Total    : Rs. %.2f\n", newOrder->total);

    printf("=======================================================================\n");
}


/* ================= DISPLAY ORDERS ================= */

void displayOrders()
{
    struct Order *temp = head;

    if (head == NULL)
    {
        printf("\nNo active orders available.\n");
        return;
    }

    printf("\n=======================================================================\n");
    printf("                            ACTIVE ORDERS\n");
    printf("=======================================================================\n");

    while (temp != NULL)
    {
        printf("\nOrder ID : %d\n", temp->orderId);
        printf("Customer : %s\n", temp->customerName);
        printf("Product  : %s\n", temp->productName);
        printf("Quantity : %d\n", temp->quantity);
        printf("Total    : Rs. %.2f\n", temp->total);
        printf("Status   : %s\n", temp->status);

        temp = temp->next;
    }
}


/* ================= CANCEL ORDER ================= */

void cancelOrder()
{
    int orderId;
    struct Order *temp = head;
    struct Order *previous = NULL;

    if (head == NULL)
    {
        printf("\nNo orders available to cancel.\n");
        return;
    }

    displayOrders();

    printf("\nEnter Order ID to cancel: ");
    scanf("%d", &orderId);

    while (temp != NULL && temp->orderId != orderId)
    {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("\nOrder ID not found!\n");
        return;
    }


    if (cancelledCount < MAX_CANCELLED)
    {
        cancelledOrders[cancelledCount].orderId =
            temp->orderId;

        strcpy(cancelledOrders[cancelledCount].customerName,
               temp->customerName);

        strcpy(cancelledOrders[cancelledCount].productName,
               temp->productName);

        cancelledCount++;
    }


    if (previous == NULL)
    {
        head = temp->next;
    }
    else
    {
        previous->next = temp->next;
    }


    for (int i = 0; i < deliveryCount; i++)
    {
        if (deliveryOrders[i].orderId == orderId)
        {
            for (int j = i; j < deliveryCount - 1; j++)
            {
                deliveryOrders[j] = deliveryOrders[j + 1];
            }

            deliveryCount--;
            break;
        }
    }


    free(temp);

    printf("\nOrder cancelled successfully!\n");
}


/* ================= VIEW LAST CANCELLED ORDER ================= */

void viewLastCancelledOrder()
{
    if (cancelledCount == 0)
    {
        printf("\nNo cancelled orders available.\n");
        return;
    }

    int index = cancelledCount - 1;

    printf("\n=======================================================================\n");
    printf("                       MOST RECENTLY CANCELLED ORDER\n");
    printf("=======================================================================\n");

    printf("Order ID : %d\n",
           cancelledOrders[index].orderId);

    printf("Customer : %s\n",
           cancelledOrders[index].customerName);

    printf("Product  : %s\n",
           cancelledOrders[index].productName);
}


/* ================= VIEW DELIVERY ORDERS ================= */

void viewDeliveryOrders()
{
    if (deliveryCount == 0)
    {
        printf("\nNo delivery orders available.\n");
        return;
    }

    printf("\n=======================================================================\n");
    printf("                           DELIVERY ORDERS\n");
    printf("=======================================================================\n");

    for (int i = 0; i < deliveryCount; i++)
    {
        printf("\nOrder ID : %d\n",
               deliveryOrders[i].orderId);

        printf("Customer : %s\n",
               deliveryOrders[i].customerName);

        printf("Product  : %s\n",
               deliveryOrders[i].productName);

        printf("Status   : %s\n",
               deliveryOrders[i].status);
    }
}


/* ================= UPDATE DELIVERY STATUS ================= */

void updateDeliveryStatus()
{
    int orderId;
    int found = 0;

    viewDeliveryOrders();

    if (deliveryCount == 0)
    {
        return;
    }

    printf("\nEnter Order ID: ");
    scanf("%d", &orderId);

    for (int i = 0; i < deliveryCount; i++)
    {
        if (deliveryOrders[i].orderId == orderId)
        {
            found = 1;

            printf("\nSelect New Status:\n");
            printf("1. Pending\n");
            printf("2. Out for Delivery\n");
            printf("3. Delivered\n");

            int choice;

            printf("Enter choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                strcpy(deliveryOrders[i].status, "Pending");
            }
            else if (choice == 2)
            {
                strcpy(deliveryOrders[i].status,
                       "Out for Delivery");
            }
            else if (choice == 3)
            {
                strcpy(deliveryOrders[i].status,
                       "Delivered");
            }
            else
            {
                printf("\nInvalid status choice!\n");
                return;
            }

            printf("\nDelivery status updated successfully!\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("\nOrder ID not found!\n");
    }
}


/* ================= MAIN FUNCTION ================= */

int main()
{
    int choice;

    do
    {
        printf("\n=======================================================================\n");
        printf("              SWEET CRUMBS BAKERY MANAGEMENT SYSTEM\n");
        printf("=======================================================================\n");

        printf("\n--- ADMIN PANEL ---\n");
        printf(" 1. View Bakery Products\n");
        printf(" 2. Add New Product\n");
        printf(" 3. Remove Product\n");
        printf(" 4. Update Product Details\n");
        printf(" 5. Check Product Expiry Dates\n");

        printf("\n--- CUSTOMER PANEL ---\n");
        printf(" 6. Place Customer Order\n");
        printf(" 7. View Active Orders\n");

        printf("\n--- ORDER MANAGEMENT ---\n");
        printf(" 8. Cancel an Order\n");
        printf(" 9. View Recently Cancelled Order\n");

        printf("\n--- DELIVERY MANAGEMENT ---\n");
        printf("10. View Delivery Orders\n");
        printf("11. Process / Update Delivery Status\n");

        printf("\n 0. Exit System\n");

        printf("=======================================================================\n");

        printf("Enter your choice: ");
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
                removeProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                checkExpiry();
                break;

            case 6:
                placeOrder();
                break;

            case 7:
                displayOrders();
                break;

            case 8:
                cancelOrder();
                break;

            case 9:
                viewLastCancelledOrder();
                break;

            case 10:
                viewDeliveryOrders();
                break;

            case 11:
                updateDeliveryStatus();
                break;

            case 0:
                printf("\nThank you for using Sweet Crumbs Bakery System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}