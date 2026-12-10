
<?php
session_start();

require_once "db_connect.php";

if ($_SERVER["REQUEST_METHOD"] !== "POST") {
    header("Location: login.html");
    exit();
}

$role = $_POST["role"] ?? "";
$username = trim($_POST["username"] ?? "");
$password = $_POST["password"] ?? "";

if (
    $username === "" ||
    $password === "" ||
    !in_array($role, ["admin", "customer", "delivery"])
) {
    die("Invalid login details. <a href='login.html'>Try again</a>");
}

// Select the correct account
if ($role === "admin") {

    $stmt = $conn->prepare(
        "SELECT admin_id AS user_id, username, password_hash
         FROM admins WHERE username = ?"
    );

} elseif ($role === "customer") {

    $stmt = $conn->prepare(
        "SELECT customer_id AS user_id,
                customer_name AS username, password_hash
         FROM customers WHERE username = ?"
    );

} else {

    $stmt = $conn->prepare(
        "SELECT staff_id AS user_id, username, password_hash
         FROM delivery_staff WHERE username = ?"
    );
}

$stmt->bind_param("s", $username);
$stmt->execute();

$result = $stmt->get_result();

if ($result->num_rows === 1) {

    $user = $result->fetch_assoc();

    if (password_verify($password, $user["password_hash"])) {

        session_regenerate_id(true);

        $_SESSION["role"] = $role;
        $_SESSION["user_id"] = $user["user_id"];
        $_SESSION["username"] = $user["username"];

       if ($role === "admin") {
    header("Location: admin.php");
} elseif ($role === "customer") {
    header("Location: customer.php");
} else {
    header("Location: delivery.php");
}
        exit();
    }
}

echo "<h2>Invalid username or password!</h2>";
echo "<a href='login.html'>Go Back to Login</a>";

$stmt->close();
$conn->close();
?>
