<?php
header("Content-Type: application/json");

$conn = new mysqli("localhost", "root", "Ayana@mcaa15", "bakery_management");

if ($conn->connect_error) {
    echo json_encode(["error" => $conn->connect_error]);
    exit;
}

$sql = "SELECT 
            o.order_id,
            c.customer_name,
            p.product_name,
            o.quantity,
            o.total,
            p.price,
            COALESCE(d.status, 'Pending') AS status
        FROM orders o
        JOIN customers c ON o.customer_id = c.customer_id
        JOIN products  p ON o.product_id  = p.product_id
        LEFT JOIN deliveries d ON o.order_id = d.order_id
        ORDER BY o.order_id";

$result = $conn->query($sql);
$orders = [];

while ($row = $result->fetch_assoc()) {
    $orders[] = $row;
}

echo json_encode($orders);
$conn->close();
?>