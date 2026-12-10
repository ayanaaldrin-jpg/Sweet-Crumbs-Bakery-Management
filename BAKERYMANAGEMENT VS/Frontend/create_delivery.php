
<?php
require_once "db.php";

$staff_name = "Delivery Staff";
$username = "delivery";
$password = "delivery123";

$password_hash = password_hash($password, PASSWORD_DEFAULT);

$stmt = $conn->prepare(
    "INSERT INTO delivery_staff (staff_name, username, password_hash)
     VALUES (?, ?, ?)"
);

$stmt->bind_param("sss", $staff_name, $username, $password_hash);

if ($stmt->execute()) {
    echo "Delivery account created successfully!";
} else {
    echo "Error: " . $stmt->error;
}

$stmt->close();
$conn->close();
?>
