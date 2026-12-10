<?php

$host = "localhost";
$user = "root";
$password = "Ayana@mcaa15";
$database = "bakery_management";

$conn = new mysqli($host, $user, $password, $database);

if ($conn->connect_error) {
    die("Database connection failed: " . $conn->connect_error);
}

$product_id = $_POST["product_id"];

$sql = "DELETE FROM products WHERE product_id = ?";

$stmt = $conn->prepare($sql);
$stmt->bind_param("i", $product_id);

if ($stmt->execute()) {
    echo "success";
} else {
    echo "error: " . $stmt->error;
}

$stmt->close();
$conn->close();

?>