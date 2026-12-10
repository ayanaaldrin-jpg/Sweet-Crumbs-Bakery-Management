#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>
#define MAX_LOCATIONS 10

char locations[MAX_LOCATIONS][50];
int graph[MAX_LOCATIONS][MAX_LOCATIONS];
int locationCount = 0;
MYSQL *connectDatabase() {
    MYSQL *conn;

    conn = mysql_init(NULL);

    if (conn == NULL) {
        printf("MySQL initialization failed!\n");
        return NULL;
    }

    conn = mysql_real_connect(
        conn,
        "localhost",
        "root",
        "Ayana@mcaa15",
        "bakery_management",
        3306,
        NULL,
        0
    );

    if (conn == NULL) {
        printf("Database connection failed!\n");
        return NULL;
    }

    printf("\nSuccessfully connected to bakery_management database!\n");

    return conn;
}

/* BST Node Structure */
struct Product {
    int productId;
    char productName[50];
    float price;
    int quantity;
    char expiryDate[20];

    struct Product *left;
    struct Product *right;
};

/* Create a New Product Node */
struct Product *createProduct(int id, char name[], float price, int quantity, char expiryDate[]) {
    struct Product *newProduct;

    newProduct = (struct Product *)malloc(sizeof(struct Product));

    newProduct->productId = id;
    strcpy(newProduct->productName, name);
    newProduct->price = price;
    newProduct->quantity = quantity;
    strcpy(newProduct->expiryDate, expiryDate);

    newProduct->left = NULL;
    newProduct->right = NULL;

    return newProduct;
}

/* Insert Product into BST */
struct Product* insertProduct(struct Product* root,
                              int id,
                              char name[],
                              float price,
                              int quantity,
                              char expiryDate[]) {

    if (root == NULL) {
        return createProduct(id, name, price, quantity, expiryDate);
    }

    if (id < root->productId) {
        root->left = insertProduct(root->left, id, name, price, quantity, expiryDate);
    }
    else if (id > root->productId) {
        root->right = insertProduct(root->right, id, name, price, quantity, expiryDate);
    }
    else {
        printf("\nProduct ID already exists!\n");
    }

    return root;
}

/* Search Product in BST */
struct Product* searchProduct(struct Product* root, int id) {

    if (root == NULL || root->productId == id) {
        return root;
    }

    if (id < root->productId) {
        return searchProduct(root->left, id);
    }

    return searchProduct(root->right, id);
}

/* Display Products in Sorted Order */
void displayProducts(struct Product* root) {

    if (root != NULL) {

        displayProducts(root->left);

        printf("\nProduct ID: %d", root->productId);
        printf("\nProduct Name: %s", root->productName);
        printf("\nPrice: %.2f", root->price);
        printf("\nQuantity: %d", root->quantity);
        printf("\nExpiry Date: %s\n", root->expiryDate);

        displayProducts(root->right);
    }
}
void preorderTraversal(struct Product *root)
{
    if (root == NULL)
        return;

    printf("%d - %s\n", root->productId, root->productName);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

void postorderTraversal(struct Product *root)
{
    if (root == NULL)
        return;

    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printf("%d - %s\n", root->productId, root->productName);
}
void addProductToDatabase(MYSQL *conn, int id, char name[], float price,
                          int quantity, char expiryDate[]) {

    char query[500];

    sprintf(query,
            "INSERT INTO products "
            "(product_id, product_name, price, quantity, expiry_date) "
            "VALUES (%d, '%s', %.2f, %d, '%s')",
            id, name, price, quantity, expiryDate);

    if (mysql_query(conn, query)) {
        printf("\nFailed to add product to database: %s\n",
               mysql_error(conn));
    }
    else {
        printf("\nProduct saved to database successfully!\n");
    }
}
void loadProductsFromDatabase(struct Product **root, MYSQL *conn) {

    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn,
        "SELECT product_id, product_name, price, quantity, expiry_date FROM products")) {

        printf("\nFailed to load products: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL) {
        printf("\nNo product data found.\n");
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL) {

        int id = atoi(row[0]);
        float price = atof(row[2]);
        int quantity = atoi(row[3]);

        *root = insertProduct(
            *root,
            id,
            row[1],
            price,
            quantity,
            row[4]
        );
    }

    mysql_free_result(result);

    printf("\nProducts loaded from database successfully!\n");
}
/* Add Delivery Location */
void addLocation() {
    if (locationCount >= MAX_LOCATIONS) {
        printf("\nMaximum number of locations reached!\n");
        return;
    }

    printf("\nEnter delivery location: ");
    scanf(" %[^\n]", locations[locationCount]);

    locationCount++;

    printf("\nDelivery location added successfully!\n");
}

/* Add Route Between Two Locations */
void addRoute() {
    int source, destination;

    if (locationCount < 2) {
        printf("\nPlease add at least two locations first.\n");
        return;
    }

    printf("\nAvailable Locations:\n");

    for (int i = 0; i < locationCount; i++) {
        printf("%d. %s\n", i, locations[i]);
    }

    printf("\nEnter source location number: ");
    scanf("%d", &source);

    printf("Enter destination location number: ");
    scanf("%d", &destination);

    if (source < 0 || source >= locationCount ||
        destination < 0 || destination >= locationCount) {

        printf("\nInvalid location number!\n");
        return;
    }

    graph[source][destination] = 1;
    graph[destination][source] = 1;

    printf("\nRoute added successfully!\n");
}

/* Display Routes */
void displayRoutes() {
    printf("\n========== DELIVERY ROUTES ==========\n");

    for (int i = 0; i < locationCount; i++) {
        printf("\n%s -> ", locations[i]);

        for (int j = 0; j < locationCount; j++) {
            if (graph[i][j] == 1) {
                printf("%s  ", locations[j]);
            }
        }
    }

    printf("\n");
}

/* BFS Traversal */
void BFS(int start) {
    int visited[MAX_LOCATIONS] = {0};
    int queue[MAX_LOCATIONS];
    int front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Delivery Route: ");

    while (front < rear) {
        int current = queue[front++];

        printf("%s -> ", locations[current]);

        for (int i = 0; i < locationCount; i++) {
            if (graph[current][i] == 1 && visited[i] == 0) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }

    printf("END\n");
}

/* DFS Traversal */
void DFSUtil(int current, int visited[]) {
    visited[current] = 1;

    printf("%s -> ", locations[current]);

    for (int i = 0; i < locationCount; i++) {
        if (graph[current][i] == 1 && visited[i] == 0) {
            DFSUtil(i, visited);
        }
    }
}

void DFS(int start) {
    int visited[MAX_LOCATIONS] = {0};

    printf("\nDFS Delivery Route: ");

    DFSUtil(start, visited);

    printf("END\n");
}

/* Delivery Route Management */
void deliveryRouteManagement() {

    int choice;
    int start;

    do {

        printf("\n========================================\n");
        printf("       DELIVERY ROUTE MANAGEMENT\n");
        printf("========================================\n");

        printf("1. Add Delivery Location\n");
        printf("2. Add Route\n");
        printf("3. Display Routes\n");
        printf("4. BFS Traversal\n");
        printf("5. DFS Traversal\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addLocation();
                break;

            case 2:
                addRoute();
                break;

            case 3:
                displayRoutes();
                break;

            case 4:
                if (locationCount == 0) {
                    printf("\nNo locations available!\n");
                }
                else {
                    printf("\nAvailable Locations:\n");

                    for (int i = 0; i < locationCount; i++) {
                        printf("%d. %s\n", i, locations[i]);
                    }

                    printf("\nEnter starting location number: ");
                    scanf("%d", &start);

                    if (start >= 0 && start < locationCount) {
                        BFS(start);
                    }
                    else {
                        printf("\nInvalid location number!\n");
                    }
                }
                break;

            case 5:
                if (locationCount == 0) {
                    printf("\nNo locations available!\n");
                }
                else {
                    printf("\nAvailable Locations:\n");

                    for (int i = 0; i < locationCount; i++) {
                        printf("%d. %s\n", i, locations[i]);
                    }

                    printf("\nEnter starting location number: ");
                    scanf("%d", &start);

                    if (start >= 0 && start < locationCount) {
                        DFS(start);
                    }
                    else {
                        printf("\nInvalid location number!\n");
                    }
                }
                break;

            case 0:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 0);
}
/* BST Product Management Menu */
void productManagement(struct Product *root, MYSQL *conn) {

    int choice;
    int id;
    char name[50];
    float price;
    int quantity;
    char expiryDate[20];

    do {

        printf("\n========================================\n");
        printf("       PRODUCT MANAGEMENT USING BST\n");
        printf("========================================\n");
        printf("1. Add Product\n");
        printf("2. Search Product by ID\n");
        printf("3. Display Products in Sorted Order\n");
printf("4. Tree Traversals\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

    case 1:
        printf("\nEnter Product ID: ");
        scanf("%d", &id);

        printf("Enter Product Name: ");
        scanf(" %[^\n]", name);

        printf("Enter Product Price: ");
        scanf("%f", &price);

        printf("Enter Quantity: ");
        scanf("%d", &quantity);

        printf("Enter Expiry Date (YYYY-MM-DD): ");
        scanf("%19s", expiryDate);

        root = insertProduct(
            root,
            id,
            name,
            price,
            quantity,
            expiryDate
        );

        addProductToDatabase(
            conn,
            id,
            name,
            price,
            quantity,
            expiryDate
        );

        printf("\nProduct added successfully!\n");
        break;

    case 2: {
        struct Product *result;

        printf("\nEnter Product ID to search: ");
        scanf("%d", &id);

        result = searchProduct(root, id);

        if (result != NULL) {
            printf("\nProduct Found!\n");
            printf("Product ID: %d\n", result->productId);
            printf("Product Name: %s\n", result->productName);
            printf("Price: %.2f\n", result->price);
            printf("Quantity: %d\n", result->quantity);
            printf("Expiry Date: %s\n", result->expiryDate);
        }
        else {
            printf("\nProduct not found!\n");
        }

        break;
    }

    case 3:
        printf("\n--- Products in Sorted Order ---\n");
        displayProducts(root);
        break;

    case 4:
        printf("\n--- Tree Traversals ---\n");

        printf("\nInorder Traversal:\n");
        displayProducts(root);

        printf("\nPreorder Traversal:\n");
        preorderTraversal(root);

        printf("\nPostorder Traversal:\n");
        postorderTraversal(root);

        break;

    case 0:
        printf("\nReturning to Main Menu...\n");
        break;

    default:
        printf("\nInvalid choice!\n");
}

    } while (choice != 0);
}

/* Main Function */
int main() {
MYSQL *conn = connectDatabase();
struct Product *root = NULL;

loadProductsFromDatabase(&root, conn);
    int choice;

    do {

        printf("\n========================================\n");
        printf("   SWEET CRUMBS BAKERY MANAGEMENT SYSTEM\n");
        printf("              PHASE 2\n");
        printf("========================================\n");

        printf("\n--- NON-LINEAR DATA STRUCTURES ---\n");
        printf("1. Product Management using BST\n");
        printf("2. Delivery Route Management using Graph\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                productManagement(root, conn);
                break;

           case 2:
    deliveryRouteManagement();
    break;

            case 0:
                printf("\nExiting Phase 2...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}