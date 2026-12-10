
<?php
session_start();
header("Content-Type: application/json");

require_once "db_connect.php";

// Allow only logged-in delivery staff
if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "delivery") {
    http_response_code(401);
    echo json_encode(["error" => "Please login as delivery staff."]);
    exit;
}

$filter = $_GET["status"] ?? "active";

$where = "";

if ($filter === "active") {
    $where = "WHERE COALESCE(d.status, 'Pending') != 'Delivered'";
} elseif ($filter === "delivered") {
    $where = "WHERE COALESCE(d.status, 'Pending') = 'Delivered'";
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
        JOIN products p ON o.product_id = p.product_id
        LEFT JOIN deliveries d ON o.order_id = d.order_id
        $where
        ORDER BY o.order_id ASC";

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
