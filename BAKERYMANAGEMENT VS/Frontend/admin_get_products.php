
<?php
session_start();
header("Content-Type: application/json");

if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "admin") {
    http_response_code(401);
    echo json_encode(["error" => "Admin login required"]);
    exit;
}

require_once "db_connect.php";

$sql = "SELECT product_id, product_name, price, quantity, expiry_date
        FROM products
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
