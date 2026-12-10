#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_PRODUCTS 20
#define MAX_QUEUE 10
#define MAX_STACK 10

/* =========================================================================
PRODUCT MANAGEMENT
========================================================================= */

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

/* =========================================================================
CUSTOMER ORDER MANAGEMENT
========================================================================= */

struct Order
{
    int orderId;
    char customerName[30];
    int productId;
    char productName[30];
    int quantity;
    float total;
    struct Order *next;
};

struct Order *orderHead = NULL;
static int nextOrderId = 1001;

/* =========================================================================
CANCELLED ORDER MANAGEMENT
========================================================================= */

struct CancelledOrder
{
    int orderId;
    char customerName[30];
    char productName[30];
};

struct CancelledOrder cancelStack[MAX_STACK];
int stackTop = -1;

/* =========================================================================
DELIVERY MANAGEMENT
========================================================================= */

struct DeliveryOrder
{
    int orderId;
    char customerName[30];
    char productName[30];
    char status[25];
};

struct DeliveryOrder deliveryQueue[MAX_QUEUE];

int queueFront = -1;
int queueRear = -1;

/* =========================================================================
PHASE 2 - BINARY SEARCH TREE (PRODUCT BST)
========================================================================= */

struct BSTNode
{
    int id;
    char name[30];
    float price;
    int quantity;
    char expiryDate[15];

    struct BSTNode *left;
    struct BSTNode *right;
};

struct BSTNode *root = NULL;

/* =========================================================================
FUNCTION PROTOTYPES
========================================================================= */

MYSQL *connectDatabase(void);

int loadProductsFromDB(void);
int getNextOrderIdFromDB(void);
void saveOrderToDB(int orderId, const char *customerName,
                   int productId, int quantity, float total);
void cancelOrderInDB(int orderId, int productId, int quantity);
void updateDeliveryStatusInDB(int orderId, const char *status);

void displayProducts();
void addProduct();
void checkExpiryDates();

void placeOrder();
void displayOrders();

void enqueueDelivery(int orderId, const char *custName, const char *prodName);
void processDelivery();
void viewDeliveryQueue();
void removeFromDeliveryQueue(int orderId);

void pushCancelledOrder(int orderId, const char *custName, const char *prodName);
void cancelOrder();
void viewLastCancelled();


/* Phase 2 - BST Function Prototypes */
struct BSTNode *createBSTNode(struct Product p);
struct BSTNode *insertBST(struct BSTNode *root, struct Product p);

void buildProductBST();

void displayBSTInorder(struct BSTNode *root);
void displayProductsBST();

struct BSTNode *searchBST(struct BSTNode *root, int productId);
void searchProductBST();
void greedyKnapsackMenu();
void dpKnapsackMenu();
void nQueensMenu();

/* =========================================================================
DATABASE CONNECTION
========================================================================= */

MYSQL *connectDatabase()
{
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return NULL;
    }

    if (mysql_real_connect(
            conn,
            "localhost",
            "root",
            "Ayana@mcaa15",
            "bakery_management",
            3306,
            NULL,
            0
        ) == NULL)
    {
        printf("Database connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return NULL;
    }

    return conn;
}

/* =========================================================================
LOAD PRODUCTS FROM DATABASE INTO LOCAL ARRAY
========================================================================= */

int loadProductsFromDB(void)
{
    MYSQL *conn = connectDatabase();
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (conn == NULL) {
        printf("\n[Warning] Using default in-memory products (DB unavailable).\n");
        return productCount;
    }

    if (mysql_query(conn,
        "SELECT product_id, product_name, price, quantity, expiry_date "
        "FROM products ORDER BY product_id"))
    {
        printf("\n[Warning] Could not load products: %s\n", mysql_error(conn));
        mysql_close(conn);
        return productCount;
    }

    result = mysql_store_result(conn);

    if (result == NULL) {
        printf("\n[Warning] No products found in database.\n");
        mysql_close(conn);
        return productCount;
    }

    int n = 0;

    while ((row = mysql_fetch_row(result)) != NULL && n < MAX_PRODUCTS) {
        products[n].id       = atoi(row[0]);
        strncpy(products[n].name, row[1], 29);
        products[n].name[29] = '\0';
        products[n].price    = atof(row[2]);
        products[n].quantity = atoi(row[3]);
        strncpy(products[n].expiryDate, row[4], 14);
        products[n].expiryDate[14] = '\0';
        n++;
    }

    productCount = n;

    mysql_free_result(result);
    mysql_close(conn);

    printf("\n[Info] Loaded %d product(s) from database.\n", productCount);
    return productCount;
}

/* =========================================================================
GET NEXT ORDER ID FROM DATABASE
========================================================================= */

int getNextOrderIdFromDB(void)
{
    MYSQL *conn = connectDatabase();
    MYSQL_RES *result;
    MYSQL_ROW row;
    int maxId = 1000;

    if (conn == NULL)
        return 1001;

    if (mysql_query(conn, "SELECT MAX(order_id) FROM orders") == 0)
    {
        result = mysql_store_result(conn);
        if (result != NULL)
        {
            row = mysql_fetch_row(result);
            if (row != NULL && row[0] != NULL)
            {
                maxId = atoi(row[0]);
            }
            mysql_free_result(result);
        }
    }

    mysql_close(conn);
    return maxId + 1;
}

/* =========================================================================
SAVE ORDER TO DATABASE
========================================================================= */

void saveOrderToDB(int orderId,
                   const char *customerName,
                   int productId,
                   int quantity,
                   float total)
{
    MYSQL *conn = connectDatabase();
    char query[600];
    int customerId = -1;

    if (conn == NULL)
    {
        printf("[DB Warning] Could not save order - DB unavailable.\n");
        return;
    }

    /* 1. Insert customer (ignore if exists) */
    snprintf(query, sizeof(query),
        "INSERT IGNORE INTO customers (customer_name) VALUES ('%s')",
        customerName);

    if (mysql_query(conn, query))
    {
        printf("[DB Error] Customer insert: %s\n", mysql_error(conn));
        mysql_close(conn);
        return;
    }

    /* 2. Get customer_id */
    snprintf(query, sizeof(query),
        "SELECT customer_id FROM customers WHERE customer_name = '%s'",
        customerName);

    if (mysql_query(conn, query))
    {
        printf("[DB Error] Customer lookup: %s\n", mysql_error(conn));
        mysql_close(conn);
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(result);

    if (row != NULL)
        customerId = atoi(row[0]);

    mysql_free_result(result);

    if (customerId == -1)
    {
        printf("[DB Error] Could not find customer.\n");
        mysql_close(conn);
        return;
    }

    /* 3. Insert order */
    snprintf(query, sizeof(query),
        "INSERT INTO orders "
        "(order_id, customer_id, product_id, quantity, total) "
        "VALUES (%d, %d, %d, %d, %.2f)",
        orderId, customerId, productId, quantity, total);

    if (mysql_query(conn, query))
    {
        printf("[DB Error] Order insert: %s\n", mysql_error(conn));
        mysql_close(conn);
        return;
    }

    /* 4. Insert delivery row */
    snprintf(query, sizeof(query),
        "INSERT INTO deliveries (order_id, status) VALUES (%d, 'Pending')",
        orderId);

    if (mysql_query(conn, query))
    {
        printf("[DB Error] Delivery insert: %s\n", mysql_error(conn));
        mysql_close(conn);
        return;
    }

    printf("[DB] Order #%d saved to database (customer: %s).\n",
           orderId, customerName);

    mysql_close(conn);
}

/* =========================================================================
CANCEL ORDER IN DATABASE
========================================================================= */

void cancelOrderInDB(int orderId, int productId, int quantity)
{
    MYSQL *conn = connectDatabase();
    char query[300];

    if (conn == NULL) return;

    /* 1. Delete delivery row first (FK constraint) */
    snprintf(query, sizeof(query),
        "DELETE FROM deliveries WHERE order_id = %d", orderId);
    if (mysql_query(conn, query))
        printf("[DB Error] Delivery delete: %s\n", mysql_error(conn));

    /* 2. Delete order row */
    snprintf(query, sizeof(query),
        "DELETE FROM orders WHERE order_id = %d", orderId);
    if (mysql_query(conn, query))
        printf("[DB Error] Order delete: %s\n", mysql_error(conn));

    /* 3. Restore product stock */
    snprintf(query, sizeof(query),
        "UPDATE products SET quantity = quantity + %d WHERE product_id = %d",
        quantity, productId);
    if (mysql_query(conn, query))
        printf("[DB Error] Stock update: %s\n", mysql_error(conn));

    printf("[DB] Order #%d cancelled and stock restored.\n", orderId);

    mysql_close(conn);
}
/* =========================================================================
UPDATE DELIVERY STATUS IN DATABASE
========================================================================= */

void updateDeliveryStatusInDB(int orderId, const char *status)
{
    MYSQL *conn = connectDatabase();
    char query[300];

    if (conn == NULL)
        return;

    snprintf(query, sizeof(query),
        "UPDATE deliveries SET status = '%s' WHERE order_id = %d",
        status, orderId);

    if (mysql_query(conn, query))
    {
        printf("[DB Error] Delivery status update: %s\n", mysql_error(conn));
    }
    else
    {
        printf("[DB] Delivery for order #%d set to '%s'.\n", orderId, status);
    }

    mysql_close(conn);
}

/* =========================================================================
PRODUCT FUNCTIONS
========================================================================= */

void displayProducts()
{
    MYSQL *conn;
    MYSQL_RES *result;
    MYSQL_ROW row;

    conn = connectDatabase();

    if (conn == NULL)
    {
        printf("\n[Error] Unable to connect to database.\n");
        return;
    }

    if (mysql_query(conn,
        "SELECT product_id, product_name, price, quantity, expiry_date FROM products"))
    {
        printf("\nQuery failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return;
    }

    result = mysql_store_result(conn);

    printf("\n=======================================================================\n");
    printf("                 AVAILABLE BAKERY PRODUCTS (MYSQL DATABASE)\n");
    printf("=======================================================================\n");

    printf("%-5s %-25s %-12s %-8s %-15s\n",
           "ID", "Product Name", "Price (Rs.)", "Stock", "Expiry Date");

    printf("-----------------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(result)))
    {
        printf("%-5s %-25s %-12s %-8s %-15s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    printf("=======================================================================\n");

    mysql_free_result(result);
    mysql_close(conn);
}


void addProduct()
{
    MYSQL *conn;
    int productId;
    char productName[30];
    float price;
    int quantity;
    char expiryDate[15];
    char query[500];

    printf("\n--- Add New Bakery Product ---\n");

    printf("Enter Product ID: ");
    scanf("%d", &productId);

    printf("Enter Product Name: ");
    scanf(" %[^\n]", productName);

    printf("Enter Price: ");
    scanf("%f", &price);

    printf("Enter Stock Quantity: ");
    scanf("%d", &quantity);

    printf("Enter Expiry Date (YYYY-MM-DD): ");
    scanf("%14s", expiryDate);

    conn = connectDatabase();

    if (conn == NULL)
    {
        printf("\n[Error] Unable to connect to database.\n");
        return;
    }

    snprintf(query, sizeof(query),
        "INSERT INTO products "
        "(product_id, product_name, price, quantity, expiry_date) "
        "VALUES (%d, '%s', %.2f, %d, '%s')",
        productId, productName, price, quantity, expiryDate);

    if (mysql_query(conn, query))
    {
        printf("\n[Error] Product could not be added: %s\n",
               mysql_error(conn));
    }
    else
    {
        printf("\n[Success] Product added successfully to MySQL database!\n");
    }

    mysql_close(conn);
}


void checkExpiryDates()
{
    loadProductsFromDB();

    printf("\n=======================================================================\n");
    printf("                         EXPIRY DATE CHECK\n");
    printf("=======================================================================\n");

    for (int i = 0; i < productCount; i++)
    {
        printf("ID: %-3d | Product: %-22s | Expiry: %s\n",
               products[i].id,
               products[i].name,
               products[i].expiryDate);
    }

    printf("=======================================================================\n");
}

/* =========================================================================
DELIVERY FUNCTIONS
========================================================================= */

void enqueueDelivery(int orderId, const char *custName, const char *prodName)
{
    if (queueRear == MAX_QUEUE - 1)
    {
        printf("[Notice] Delivery list is at full capacity.\n");
        return;
    }

    if (queueFront == -1)
        queueFront = 0;

    queueRear++;

    deliveryQueue[queueRear].orderId = orderId;

    strncpy(deliveryQueue[queueRear].customerName, custName, 29);
    deliveryQueue[queueRear].customerName[29] = '\0';

    strncpy(deliveryQueue[queueRear].productName, prodName, 29);
    deliveryQueue[queueRear].productName[29] = '\0';

    strcpy(deliveryQueue[queueRear].status, "Pending");

    printf("[Delivery Update] Order #%d added for delivery (Status: Pending).\n",
           orderId);
}


void removeFromDeliveryQueue(int orderId)
{
    if (queueFront == -1 || queueFront > queueRear)
        return;

    int found = -1;

    for (int i = queueFront; i <= queueRear; i++)
    {
        if (deliveryQueue[i].orderId == orderId)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
        return;

    for (int i = found; i < queueRear; i++)
        deliveryQueue[i] = deliveryQueue[i + 1];

    queueRear--;

    if (queueRear < queueFront)
    {
        queueFront = -1;
        queueRear = -1;
    }

    printf("[Delivery Update] Order #%d removed from delivery list.\n",
           orderId);
}


void processDelivery()
{
    if (queueFront == -1 || queueFront > queueRear)
    {
        printf("\n[Notice] No pending orders for delivery.\n");
        return;
    }

    printf("\n============================================\n");
    printf("           PROCESSING NEXT DELIVERY\n");
    printf("============================================\n");

    printf("Order ID : %d\n", deliveryQueue[queueFront].orderId);
    printf("Customer : %s\n", deliveryQueue[queueFront].customerName);
    printf("Product  : %s\n", deliveryQueue[queueFront].productName);

    if (strcmp(deliveryQueue[queueFront].status, "Pending") == 0)
    {
        strcpy(deliveryQueue[queueFront].status, "Out for Delivery");
        printf("Status Updated -> Out for Delivery\n");

        updateDeliveryStatusInDB(deliveryQueue[queueFront].orderId,
                                 "Out for Delivery");
    }
    else
    {
        strcpy(deliveryQueue[queueFront].status, "Delivered");
        printf("Status Updated -> Delivered (Completed)\n");

        updateDeliveryStatusInDB(deliveryQueue[queueFront].orderId,
                                 "Delivered");

        queueFront++;

        if (queueFront > queueRear)
        {
            queueFront = -1;
            queueRear = -1;
        }
    }

    printf("============================================\n");
}


void viewDeliveryQueue()
{
    if (queueFront == -1 || queueFront > queueRear)
    {
        printf("\n[Notice] No orders available for delivery.\n");
        return;
    }

    printf("\n=======================================================================\n");
    printf("                         DELIVERY ORDERS\n");
    printf("=======================================================================\n");

    printf("%-10s %-22s %-22s %-15s\n",
           "Order ID", "Customer", "Product", "Status");

    printf("-----------------------------------------------------------------------\n");

    for (int i = queueFront; i <= queueRear; i++)
    {
        printf("%-10d %-22s %-22s %-15s\n",
               deliveryQueue[i].orderId,
               deliveryQueue[i].customerName,
               deliveryQueue[i].productName,
               deliveryQueue[i].status);
    }

    printf("=======================================================================\n");
}

/* =========================================================================
CUSTOMER ORDER FUNCTIONS
========================================================================= */

void placeOrder()
{
    loadProductsFromDB();

    int productChoice;
    int quantity;
    char customerName[30];

    displayProducts();

    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", customerName);

    printf("Select Product ID: ");
    scanf("%d", &productChoice);

    int foundIndex = -1;

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == productChoice)
        {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1)
    {
        printf("\n[Error] Invalid Product ID!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0)
    {
        printf("\n[Error] Quantity must be at least 1!\n");
        return;
    }

    if (quantity > products[foundIndex].quantity)
    {
        printf("\n[Error] Only %d item(s) available in stock!\n",
               products[foundIndex].quantity);
        return;
    }

    struct Order *newOrder =
        (struct Order *)malloc(sizeof(struct Order));

    if (newOrder == NULL)
    {
        printf("\n[Error] Memory allocation failed!\n");
        return;
    }

    newOrder->orderId = nextOrderId++;

    strncpy(newOrder->customerName, customerName, 29);
    newOrder->customerName[29] = '\0';

    newOrder->productId = products[foundIndex].id;

    strncpy(newOrder->productName, products[foundIndex].name, 29);
    newOrder->productName[29] = '\0';

    newOrder->quantity = quantity;
    newOrder->total = products[foundIndex].price * quantity;
    newOrder->next = NULL;

    if (orderHead == NULL)
    {
        orderHead = newOrder;
    }
    else
    {
        struct Order *temp = orderHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newOrder;
    }

    products[foundIndex].quantity -= quantity;

    printf("\n============================================\n");
    printf("             ORDER CONFIRMED\n");
    printf("============================================\n");
    printf("Order ID : %d\n", newOrder->orderId);
    printf("Customer : %s\n", newOrder->customerName);
    printf("Product  : %s\n", newOrder->productName);
    printf("Quantity : %d\n", newOrder->quantity);
    printf("Total    : Rs. %.2f\n", newOrder->total);
    printf("============================================\n");

    enqueueDelivery(
        newOrder->orderId,
        newOrder->customerName,
        newOrder->productName
    );

    saveOrderToDB(
        newOrder->orderId,
        newOrder->customerName,
        newOrder->productId,
        newOrder->quantity,
        newOrder->total
    );
}


void displayOrders()
{
    MYSQL *conn = connectDatabase();
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (conn == NULL)
    {
        printf("\n[Error] Unable to connect to database.\n");
        return;
    }

    const char *sql =
        "SELECT o.order_id, c.customer_name, p.product_name, "
        "       o.quantity, o.total "
        "FROM orders o "
        "JOIN customers c ON o.customer_id = c.customer_id "
        "JOIN products  p ON o.product_id  = p.product_id "
        "ORDER BY o.order_id";

    if (mysql_query(conn, sql))
    {
        printf("\nQuery failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("\n[Error] Could not retrieve orders.\n");
        mysql_close(conn);
        return;
    }

    int rowCount = (int)mysql_num_rows(result);

    if (rowCount == 0)
    {
        printf("\n[Notice] No active customer orders in database.\n");
        mysql_free_result(result);
        mysql_close(conn);
        return;
    }

    printf("\n=======================================================================\n");
    printf("                 CUSTOMER ORDERS (MYSQL DATABASE)\n");
    printf("=======================================================================\n");

    printf("%-10s %-20s %-22s %-8s %-10s\n",
           "Order ID", "Customer", "Product", "Qty", "Total (Rs)");

    printf("-----------------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        printf("%-10s %-20s %-22s %-8s %-10s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    printf("=======================================================================\n");
    printf("Total orders: %d\n", rowCount);

    mysql_free_result(result);
    mysql_close(conn);
}

/* =========================================================================
CANCELLED ORDER FUNCTIONS
========================================================================= */

void pushCancelledOrder(int orderId, const char *custName, const char *prodName)
{
    if (stackTop == MAX_STACK - 1)
    {
        printf("[Notice] Cancelled order storage is full.\n");
        return;
    }

    stackTop++;

    cancelStack[stackTop].orderId = orderId;

    strncpy(cancelStack[stackTop].customerName, custName, 29);
    cancelStack[stackTop].customerName[29] = '\0';

    strncpy(cancelStack[stackTop].productName, prodName, 29);
    cancelStack[stackTop].productName[29] = '\0';

    printf("[Cancellation Update] Order #%d recorded successfully.\n", orderId);
}


void cancelOrder()
{
    loadProductsFromDB();

    if (orderHead == NULL)
    {
        printf("\n[Notice] No orders available to cancel.\n");
        return;
    }

    int targetId;

    printf("\nEnter Order ID to Cancel: ");
    scanf("%d", &targetId);

    struct Order *temp = orderHead;
    struct Order *prev = NULL;

    while (temp != NULL && temp->orderId != targetId)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("\n[Error] Order ID %d not found in active orders!\n", targetId);
        return;
    }

    /* Restore in-memory stock */
    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == temp->productId)
        {
            products[i].quantity += temp->quantity;
            break;
        }
    }

    pushCancelledOrder(temp->orderId, temp->customerName, temp->productName);
    removeFromDeliveryQueue(temp->orderId);

    /* Sync to DB */
    cancelOrderInDB(temp->orderId, temp->productId, temp->quantity);

    if (prev == NULL)
        orderHead = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("\n[Success] Order #%d cancelled successfully!\n", targetId);
    printf("Order removed from active orders and delivery records.\n");
}


void viewLastCancelled()
{
    if (stackTop == -1)
    {
        printf("\n[Notice] No cancelled orders available.\n");
        return;
    }

    printf("\n============================================\n");
    printf("          MOST RECENT CANCELLED ORDER\n");
    printf("============================================\n");

    printf("Order ID : %d\n", cancelStack[stackTop].orderId);
    printf("Customer : %s\n", cancelStack[stackTop].customerName);
    printf("Product  : %s\n", cancelStack[stackTop].productName);

    printf("============================================\n");
}

/* =========================================================================
PHASE 2 - BINARY SEARCH TREE FUNCTIONS
========================================================================= */

struct BSTNode *createBSTNode(struct Product p)
{
    struct BSTNode *newNode =
        (struct BSTNode *)malloc(sizeof(struct BSTNode));

    if (newNode == NULL)
    {
        printf("\n[Error] Memory allocation failed!\n");
        return NULL;
    }

    newNode->id = p.id;
    strcpy(newNode->name, p.name);
    newNode->price = p.price;
    newNode->quantity = p.quantity;
    strcpy(newNode->expiryDate, p.expiryDate);

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


struct BSTNode *insertBST(struct BSTNode *root, struct Product p)
{
    if (root == NULL)
        return createBSTNode(p);

    if (p.id < root->id)
        root->left = insertBST(root->left, p);
    else if (p.id > root->id)
        root->right = insertBST(root->right, p);

    return root;
}


void buildProductBST()
{
    loadProductsFromDB();

    root = NULL;

    for (int i = 0; i < productCount; i++)
        root = insertBST(root, products[i]);

    printf("\n[Success] Product BST rebuilt from database (%d products).\n",
           productCount);
}


void displayBSTInorder(struct BSTNode *root)
{
    if (root != NULL)
    {
        displayBSTInorder(root->left);

        printf("%-5d %-25s Rs. %-10.2f %-8d %-15s\n",
               root->id, root->name, root->price,
               root->quantity, root->expiryDate);

        displayBSTInorder(root->right);
    }
}


void displayProductsBST()
{
    if (root == NULL)
    {
        printf("\n[Notice] BST has not been created yet.\n");
        printf("Please choose 'Build Product BST' first.\n");
        return;
    }

    printf("\n=======================================================================\n");
    printf("              PRODUCTS DISPLAYED USING BST (SORTED ORDER)\n");
    printf("=======================================================================\n");

    printf("%-5s %-25s %-14s %-8s %-15s\n",
           "ID", "Product Name", "Price", "Stock", "Expiry Date");

    printf("-----------------------------------------------------------------------\n");

    displayBSTInorder(root);

    printf("=======================================================================\n");
}


struct BSTNode *searchBST(struct BSTNode *root, int productId)
{
    if (root == NULL || root->id == productId)
        return root;

    if (productId < root->id)
        return searchBST(root->left, productId);

    return searchBST(root->right, productId);
}


void searchProductBST()
{
    if (root == NULL)
    {
        printf("\n[Notice] BST has not been created yet.\n");
        printf("Please build the Product BST first.\n");
        return;
    }

    int productId;

    printf("\nEnter Product ID to Search: ");
    scanf("%d", &productId);

    struct BSTNode *result = searchBST(root, productId);

    if (result == NULL)
    {
        printf("\n[Error] Product not found in BST.\n");
    }
    else
    {
        printf("\n============================================\n");
        printf("          PRODUCT FOUND USING BST\n");
        printf("============================================\n");
        printf("Product ID   : %d\n", result->id);
        printf("Product Name : %s\n", result->name);
        printf("Price        : Rs. %.2f\n", result->price);
        printf("Stock        : %d\n", result->quantity);
        printf("Expiry Date  : %s\n", result->expiryDate);
        printf("============================================\n");
    }
}
/* =========================================================================
PHASE 4: GREEDY - FRACTIONAL KNAPSACK
========================================================================= */
struct KnapProduct { int id; char name[30]; float price; float weight; float ratio; float fraction; };

int compareRatio(const void *a, const void *b) {
    struct KnapProduct *p1 = (struct KnapProduct *)a;
    struct KnapProduct *p2 = (struct KnapProduct *)b;
    if (p2->ratio > p1->ratio) return 1;
    if (p2->ratio < p1->ratio) return -1;
    return 0;
}

void greedyKnapsackMenu() {
    struct KnapProduct p[] = {
        {1, "Chocolate Cake", 450.0, 2.0, 0, 0},
        {2, "Black Forest", 500.0, 3.0, 0, 0},
        {3, "Bread", 50.0, 1.0, 0, 0},
        {4, "Cookies", 120.0, 1.5, 0, 0},
        {5, "Mysore Pak", 250.0, 2.5, 0, 0}
    };
    int n = 5, i;
    float capacity = 6.0;

    for (i = 0; i < n; i++) p[i].ratio = p[i].price / p[i].weight;
    qsort(p, n, sizeof(struct KnapProduct), compareRatio);

    float rem = capacity, total = 0.0;
    for (i = 0; i < n; i++) {
        if (rem >= p[i].weight) {
            p[i].fraction = 1.0; total += p[i].price; rem -= p[i].weight;
        } else {
            p[i].fraction = rem / p[i].weight; total += p[i].price * p[i].fraction; rem = 0; break;
        }
    }

    printf("\n--- GREEDY: FRACTIONAL KNAPSACK ---\nBag Capacity: %.2f kg\n", capacity);
    for (i = 0; i < n; i++) {
        if (p[i].fraction > 0) printf("%-20s Taken: %.0f%%\n", p[i].name, p[i].fraction * 100);
    }
    printf("Total Value Loaded: Rs. %.2f\n", total);
}

/* =========================================================================
PHASE 4: DP - 0/1 KNAPSACK
========================================================================= */
void dpKnapsackMenu() {
    int val[] = {450, 500, 50, 120, 250};
    int wt[]  = {2, 3, 1, 2, 3};
    
    int n = 5, W = 6;
    int dp[6][7] = {0};
    
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (wt[i-1] <= w) {
                int take = val[i-1] + dp[i-1][w - wt[i-1]];
                int skip = dp[i-1][w];
                dp[i][w] = (take > skip) ? take : skip;
            } else {
                dp[i][w] = dp[i-1][w];
            }
        }
    }
    
    printf("\n--- DP: 0/1 KNAPSACK ---\nBag Capacity: %d units\nMax Value: Rs. %d\n", W, dp[n][W]);
}

/* =========================================================================
PHASE 4: BACKTRACKING - N-QUEENS
========================================================================= */
int boardQ[10][10];
int solCount = 0;

int isSafeQ(int row, int col, int n) {
    for (int i = 0; i < row; i++) if (boardQ[i][col]) return 0;
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) if (boardQ[i][j]) return 0;
    for (int i = row, j = col; i >= 0 && j < n; i--, j++) if (boardQ[i][j]) return 0;
    return 1;
}

void solveNQ(int row, int n) {
    if (row == n) {
        solCount++;
        printf("\nSolution %d:\n", solCount);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) printf(boardQ[i][j] ? " Q " : " . ");
            printf("\n");
        }
        return;
    }
    for (int col = 0; col < n; col++) {
        if (isSafeQ(row, col, n)) {
            boardQ[row][col] = 1;
            solveNQ(row + 1, n);
            boardQ[row][col] = 0; /* Backtrack */
        }
    }
}

void nQueensMenu() {
    int n;
    printf("\nEnter N for Bakery Counter Placement (4 to 8): ");
    scanf("%d", &n);
    if (n < 4 || n > 8) { printf("Invalid size.\n"); return; }
    
    solCount = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) boardQ[i][j] = 0;
    
    solveNQ(0, n);
    printf("\nTotal solutions: %d\n", solCount);
}
/* =========================================================================
MAIN MENU
========================================================================= */

int main()
{
    loadProductsFromDB();
    nextOrderId = getNextOrderIdFromDB();

    printf("\n[Info] Next order ID will be: %d\n", nextOrderId);

    int choice;

    do
    {
        printf("\n=======================================================================\n");
        printf("           SWEET CRUMBS: BAKERY ORDER MANAGEMENT SYSTEM\n");
        printf("=======================================================================\n");

        printf("--- ADMIN ---\n");
        printf(" 1. View Bakery Catalog\n");
        printf(" 2. Add New Product\n");
        printf(" 3. Check Expiry Dates\n");

        printf("\n--- CUSTOMER ---\n");
        printf(" 4. Place Customer Order\n");
        printf(" 5. View Active Orders\n");

        printf("\n--- ORDER CANCELLATION ---\n");
        printf(" 6. Cancel an Order\n");
        printf(" 7. View Last Cancelled Order\n");

        printf("\n--- DELIVERY ---\n");
        printf(" 8. View Delivery Orders\n");
        printf(" 9. Process / Update Delivery Status\n");

        printf("\n--- PHASE 2: BINARY SEARCH TREE ---\n");
        printf("10. Build Product BST\n");
        printf("11. Display Products Using BST (Sorted Order)\n");
        printf("12. Search Product Using BST\n");
        printf("\n--- PHASE 4: ALGORITHMS ---\n");
printf("13. Greedy: Fractional Knapsack\n");
printf("14. DP: 0/1 Knapsack\n");
printf("15. Backtracking: N-Queens\n");
        printf("\n 0. Exit System\n");
        printf("=======================================================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:  displayProducts();       break;
            case 2:  addProduct();            break;
            case 3:  checkExpiryDates();      break;
            case 4:  placeOrder();            break;
            case 5:  displayOrders();         break;
            case 6:  cancelOrder();           break;
            case 7:  viewLastCancelled();     break;
            case 8:  viewDeliveryQueue();     break;
            case 9:  processDelivery();       break;
            case 10: buildProductBST();       break;
            case 11: displayProductsBST();    break;
            case 12: searchProductBST();      break;
            case 13:
    greedyKnapsackMenu();
    break;

case 14:
    dpKnapsackMenu();
    break;

case 15:
    nQueensMenu();
    break;

            case 0:
                printf("\nThank you for using Sweet Crumbs Bakery Management System!\n");
                printf("Exiting program...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}