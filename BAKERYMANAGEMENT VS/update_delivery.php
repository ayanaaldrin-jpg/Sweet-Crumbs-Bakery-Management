<?php
$conn = new mysqli("localhost", "root", "Ayana@mcaa15", "bakery_management");

if ($conn->connect_error) {
    die("error: " . $conn->connect_error);
}

$order_id = $_POST["order_id"];
$status   = $_POST["status"];

$stmt = $conn->prepare(
    "UPDATE deliveries SET status = ? WHERE order_id = ?"
);
$stmt->bind_param("si", $status, $order_id);

if ($stmt->execute()) {
    echo "success";
} else {
    echo "error: " . $stmt->error;
}

$stmt->close();
$conn->close();
?>