<?php
$conn = new mysqli("localhost", "root", "Ayana@mcaa15", "bakery_management");

if ($conn->connect_error) {
    die("error: " . $conn->connect_error);
}

$customer_name = $_POST["customer_name"];
$product_id    = $_POST["product_id"];
$quantity      = $_POST["quantity"];

// 1. Get product price and check stock
$res = $conn->query("SELECT price, quantity FROM products WHERE product_id = $product_id");
$prod = $res->fetch_assoc();
$price = $prod['price'];
$stock = $prod['quantity'];

if ($stock < $quantity) {
    die("error: Not enough stock available");
}

$total = $price * $quantity;

// 2. Insert or find customer
$conn->query("INSERT IGNORE INTO customers (customer_name) VALUES ('$customer_name')");
$res = $conn->query("SELECT customer_id FROM customers WHERE customer_name = '$customer_name'");
$cust = $res->fetch_assoc();
$customer_id = $cust['customer_id'];

// 3. Generate Order ID
$res = $conn->query("SELECT MAX(order_id) AS max_id FROM orders");
$row = $res->fetch_assoc();
$next_id = ($row['max_id'] === null) ? 1001 : $row['max_id'] + 1;

// 4. Insert Order
$sql = "INSERT INTO orders (order_id, customer_id, product_id, quantity, total) 
        VALUES ($next_id, $customer_id, $product_id, $quantity, $total)";
$conn->query($sql);

// 5. Insert Delivery
$sql = "INSERT INTO deliveries (order_id, status) VALUES ($next_id, 'Pending')";
$conn->query($sql);

// 6. Update Stock
$sql = "UPDATE products SET quantity = quantity - $quantity WHERE product_id = $product_id";
$conn->query($sql);

echo "success";
$conn->close();
?>