CREATE DATABASE IF NOT EXISTS bakery_management;

USE bakery_management;

CREATE TABLE IF NOT EXISTS products
(
    product_id INT PRIMARY KEY,
    product_name VARCHAR(50),
    price DECIMAL(10,2),
    quantity INT,
    expiry_date DATE
);

CREATE TABLE IF NOT EXISTS customers
(
    customer_id INT PRIMARY KEY AUTO_INCREMENT,
    customer_name VARCHAR(50)
);

CREATE TABLE IF NOT EXISTS orders
(
    order_id INT PRIMARY KEY,
    customer_id INT,
    product_id INT,
    quantity INT,
    total DECIMAL(10,2),

    FOREIGN KEY (customer_id)
        REFERENCES customers(customer_id),

    FOREIGN KEY (product_id)
        REFERENCES products(product_id)
);

CREATE TABLE IF NOT EXISTS deliveries
(
    delivery_id INT PRIMARY KEY AUTO_INCREMENT,
    order_id INT,
    status VARCHAR(30),

    FOREIGN KEY (order_id)
        REFERENCES orders(order_id)
);