#include <stdio.h>
#include <mysql/mysql.h>

int main(void) {
    MYSQL *conn;
    MYSQL_RES *result;
    MYSQL_ROW row;

    conn = mysql_init(NULL);

    if (conn == NULL) {
        printf("MySQL initialization failed!\n");
        return 1;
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
        printf("%s\n", mysql_error(conn));
        return 1;
    }

    printf("Successfully connected to bakery_management database!\n\n");

    /* Execute SQL query */
    if (mysql_query(conn, "SELECT * FROM products")) {
        printf("Query failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    /* Store query result */
    result = mysql_store_result(conn);

    printf("PRODUCT LIST\n");
    printf("-------------------------------------------------\n");

    /* Display rows */
    while ((row = mysql_fetch_row(result))) {
        printf("ID: %s\n", row[0]);
        printf("Product: %s\n", row[1]);
        printf("Price: %s\n", row[2]);
        printf("Quantity: %s\n", row[3]);
        printf("Expiry Date: %s\n", row[4]);
        printf("-------------------------------------------------\n");
    }

    mysql_free_result(result);
    mysql_close(conn);

    return 0;
}