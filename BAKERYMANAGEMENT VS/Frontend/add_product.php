<?php

$host = "localhost";
$user = "root";
$password = "Ayana@mcaa15";
$database = "bakery_management";

$conn = new mysqli($host, $user, $password, $database);

if ($conn->connect_error) {
    die("Database connection failed: " . $conn->connect_error);
}


/* Get data sent from Admin website */

$name = $_POST["name"];
$price = $_POST["price"];
$quantity = $_POST["quantity"];
$expiry = $_POST["expiry"];


/* Find the next product ID */

$result = $conn->query(
    "SELECT MAX(product_id) AS max_id FROM products"
);

$row = $result->fetch_assoc();

$nextId = ($row["max_id"] === null)
    ? 1
    : $row["max_id"] + 1;


/* Insert product */

$sql = "INSERT INTO products
        (product_id, product_name, price, quantity, expiry_date)
        VALUES (?, ?, ?, ?, ?)";

$stmt = $conn->prepare($sql);

$stmt->bind_param(
    "isdis",
    $nextId,
    $name,
    $price,
    $quantity,
    $expiry
);


if ($stmt->execute()) {

    echo "success";

} else {

    echo "error: " . $stmt->error;

}


$stmt->close();
$conn->close();

?>