#include <stdio.h>

#define MAX_ORDERS 5

struct DeliveryOrder
{
    int orderId;
    char customerName[30];
    char productName[30];
};

struct DeliveryOrder queue[MAX_ORDERS];

int front = -1;
int rear = -1;

void addDeliveryOrder()
{
    if (rear == MAX_ORDERS - 1)
    {
        printf("\nDelivery queue is full!\n");
        return;
    }

    struct DeliveryOrder newOrder;

    printf("\nEnter Order ID: ");
    scanf("%d", &newOrder.orderId);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", newOrder.customerName);

    printf("Enter Product Name: ");
    scanf(" %[^\n]", newOrder.productName);

    if (front == -1)
    {
        front = 0;
    }

    rear++;

    queue[rear] = newOrder;

    printf("\nOrder added to delivery queue!\n");
}

void processDelivery()
{
    if (front == -1 || front > rear)
    {
        printf("\nNo pending delivery orders.\n");
        return;
    }

    printf("        DELIVERY IN PROGRESS\n");
  

    printf("Order ID : %d\n", queue[front].orderId);
    printf("Customer : %s\n", queue[front].customerName);
    printf("Product  : %s\n", queue[front].productName);

    printf("\nOrder is now out for delivery.\n");

    front++;

    if (front > rear)
    {
        front = -1;
        rear = -1;
    }
}

void displayDeliveryQueue()
{
    if (front == -1 || front > rear)
    {
        printf("\nNo pending delivery orders.\n");
        return;
    }

    printf("        PENDING DELIVERY ORDERS\n");
  

    for (int i = front; i <= rear; i++)
    {
        printf("\nOrder ID : %d", queue[i].orderId);
        printf("\nCustomer : %s", queue[i].customerName);
        printf("\nProduct  : %s\n", queue[i].productName);
    }
}

int main()
{
    int choice;

    
    printf("      BAKERY DELIVERY SYSTEM\n");
    

    do
    {
        printf("\n1. Add Order to Delivery Queue");
        printf("\n2. Process Delivery");
        printf("\n3. View Pending Deliveries");
        printf("\n4. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addDeliveryOrder();
                break;

            case 2:
                processDelivery();
                break;

            case 3:
                displayDeliveryQueue();
                break;

            case 4:
                printf("\nExiting Delivery System...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}