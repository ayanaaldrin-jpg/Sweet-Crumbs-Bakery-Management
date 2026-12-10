
<?php
session_start();
header("Content-Type: application/json");

require_once "db_connect.php";

// Allow only logged-in customers
if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "customer") {
    http_response_code(401);
    echo json_encode(["error" => "Please login as a customer."]);
    exit;
}

// Retrieve available bakery products
$sql = "SELECT product_id, product_name, price, quantity
        FROM products
        WHERE quantity > 0
        ORDER BY product_id";

$result = $conn->query($sql);

$products = [];

if ($result) {
    while ($row = $result->fetch_assoc()) {
        $products[] = $row;
    }
}

echo json_encode($products);

$conn->close();
?>
