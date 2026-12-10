#include <stdio.h>

#define MAX_ORDERS 5

struct CancelledOrder
{
    int orderId;
    char customerName[30];
    char productName[30];
};

struct CancelledOrder stack[MAX_ORDERS];

int top = -1;

void cancelOrder()
{
    if (top == MAX_ORDERS - 1)
    {
        printf("\nCancellation stack is full!\n");
        return;
    }

    struct CancelledOrder order;

    printf("\nEnter Order ID: ");
    scanf("%d", &order.orderId);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", order.customerName);

    printf("Enter Product Name: ");
    scanf(" %[^\n]", order.productName);

    top++;

    stack[top] = order;

    printf("\nOrder cancelled successfully!\n");
}

void viewLastCancelled()
{
    if (top == -1)
    {
        printf("\nNo cancelled orders available.\n");
        return;
    }

    printf("       LAST CANCELLED ORDER\n");
   

    printf("Order ID : %d\n", stack[top].orderId);
    printf("Customer : %s\n", stack[top].customerName);
    printf("Product  : %s\n", stack[top].productName);
}

void removeLastCancelled()
{
    if (top == -1)
    {
        printf("\nNo cancelled orders available.\n");
        return;
    }

    printf("\nRemoving cancelled order...\n");
    printf("Order ID : %d\n", stack[top].orderId);

    top--;

    printf("Order removed from cancellation stack.\n");
}

int main()
{
    int choice;

    printf("====================================\n");
    printf("       BAKERY ORDER MANAGEMENT\n");
    printf("          STACK MODULE\n");
    printf("====================================\n");

    do
    {
        printf("\n1. Cancel Order");
        printf("\n2. View Last Cancelled Order");
        printf("\n3. Remove Last Cancelled Order");
        printf("\n4. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                cancelOrder();
                break;

            case 2:
                viewLastCancelled();
                break;

            case 3:
                removeLastCancelled();
                break;

            case 4:
                printf("\nExiting Stack Module...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}