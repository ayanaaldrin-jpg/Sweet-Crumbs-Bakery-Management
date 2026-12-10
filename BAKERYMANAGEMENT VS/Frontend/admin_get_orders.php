
<?php
session_start();
header("Content-Type: application/json");

if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "admin") {
    http_response_code(401);
    echo json_encode(["error" => "Admin login required"]);
    exit;
}

require_once "db_connect.php";

$sql = "SELECT
            o.order_id,
            c.customer_name,
            p.product_name,
            o.quantity,
            o.total,
            COALESCE(d.status, 'Pending') AS status
        FROM orders o
        JOIN customers c ON o.customer_id = c.customer_id
        JOIN products p ON o.product_id = p.product_id
        LEFT JOIN deliveries d ON o.order_id = d.order_id
        ORDER BY o.order_id DESC";

$result = $conn->query($sql);

$orders = [];

if ($result) {
    while ($row = $result->fetch_assoc()) {
        $orders[] = $row;
    }
}

echo json_encode($orders);

$conn->close();
?>
