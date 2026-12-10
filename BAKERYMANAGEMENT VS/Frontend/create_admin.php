
<?php
$conn = new mysqli("localhost", "root", "Ayana@mcaa15", "bakery_management");

if ($conn->connect_error) {
    die("Database connection failed");
}

$username = "admin";
$email = "admin@sweetcrumbs.com";
$password = "admin123";

$hash = password_hash($password, PASSWORD_DEFAULT);

$stmt = $conn->prepare(
    "INSERT INTO admins (username, email, password_hash)
     VALUES (?, ?, ?)"
);

$stmt->bind_param("sss", $username, $email, $hash);

if ($stmt->execute()) {
    echo "Admin account created successfully!";
} else {
    echo "Error: " . $stmt->error;
}

$stmt->close();
$conn->close();
?>
