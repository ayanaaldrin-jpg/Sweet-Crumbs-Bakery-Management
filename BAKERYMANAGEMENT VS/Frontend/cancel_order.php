<?php
$conn = new mysqli("localhost", "root", "Ayana@mcaa15", "bakery_management");

if ($conn->connect_error) {
    die("error: " . $conn->connect_error);
}

$order_id = $_POST["order_id"];

// 1. Get order details to restore stock and log cancellation
$res = $conn->query("SELECT o.product_id, o.quantity, c.customer_name, p.product_name 
                     FROM orders o 
                     JOIN customers c ON o.customer_id = c.customer_id 
                     JOIN products p ON o.product_id = p.product_id 
                     WHERE o.order_id = $order_id");
$order = $res->fetch_assoc();

if (!$order) {
    die("error: Order not found");
}

$product_id = $order['product_id'];
$quantity   = $order['quantity'];
$cust_name  = $order['customer_name'];
$prod_name  = $order['product_name'];

// 2. Restore product stock
$conn->query("UPDATE products SET quantity = quantity + $quantity WHERE product_id = $product_id");

// 3. Log to the Cancellations Table (Phase 1 Stack)
$conn->query("INSERT INTO cancellations (order_id, customer_name, product_name) 
              VALUES ($order_id, '$cust_name', '$prod_name')");

// 4. Delete from Deliveries (Foreign Key constraint)
$conn->query("DELETE FROM deliveries WHERE order_id = $order_id");

// 5. Delete from Orders
$conn->query("DELETE FROM orders WHERE order_id = $order_id");

echo "success";
$conn->close();
?>