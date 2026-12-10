
<?php

$conn = new mysqli(
    "localhost",
    "root",
    "Ayana@mcaa15",
    "bakery_management"
);

if ($conn->connect_error) {
    die("Database Connection Failed: " . $conn->connect_error);
}

$conn->set_charset("utf8mb4");

?>
