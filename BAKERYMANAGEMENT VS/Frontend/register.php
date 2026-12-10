
<?php
require_once "db.php";

$message = "";

if ($_SERVER["REQUEST_METHOD"] === "POST") {

    $customer_name = trim($_POST["customer_name"]);
    $username = trim($_POST["username"]);
    $password = $_POST["password"];

    if ($customer_name === "" || $username === "" || $password === "") {
        $message = "Please fill in all fields.";
    } else {

        $password_hash = password_hash($password, PASSWORD_DEFAULT);

        $stmt = $conn->prepare(
            "INSERT INTO customers (customer_name, username, password_hash)
             VALUES (?, ?, ?)"
        );

        $stmt->bind_param(
            "sss",
            $customer_name,
            $username,
            $password_hash
        );

        if ($stmt->execute()) {
            $message = "Registration successful! You can now login.";
        } else {
            $message = "Username or customer name already exists. Try another.";
        }

        $stmt->close();
    }
}
?>

<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Customer Registration - Sweet Crumbs</title>

<style>
* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
    font-family: Arial, sans-serif;
}

body {
    background: #f8f3ed;
    color: #3d2b1f;
    min-height: 100vh;
    display: flex;
    flex-direction: column;
}

header, footer {
    background: #5a3825;
    color: white;
    text-align: center;
    padding: 20px;
}

.container {
    width: 90%;
    max-width: 440px;
    margin: 60px auto;
    background: white;
    padding: 35px;
    border-radius: 12px;
    box-shadow: 0 5px 15px rgba(0,0,0,0.08);
}

h2 {
    text-align: center;
    color: #5a3825;
    margin-bottom: 25px;
}

input {
    width: 100%;
    padding: 13px;
    margin-bottom: 18px;
    border: 1px solid #eadfd5;
    border-radius: 6px;
    font-size: 15px;
}

button {
    width: 100%;
    padding: 13px;
    background: #5a3825;
    color: white;
    border: none;
    border-radius: 6px;
    font-size: 16px;
    cursor: pointer;
}

button:hover {
    background: #7a4d32;
}

.message {
    text-align: center;
    margin-bottom: 18px;
    color: #5a3825;
}

a {
    display: block;
    text-align: center;
    margin-top: 20px;
    color: #5a3825;
    text-decoration: none;
}
</style>
</head>

<body>

<header>
    <h2 style="color:white; margin:0;">Sweet Crumbs Bakery</h2>
    <p>Customer Registration</p>
</header>

<div class="container">

    <h2>Create Your Account</h2>

    <?php if ($message !== ""): ?>
        <p class="message">
            <?php echo htmlspecialchars($message); ?>
        </p>
    <?php endif; ?>

    <form method="POST" action="register.php">

        <input type="text"
               name="customer_name"
               placeholder="Full Name"
               required>

        <input type="text"
               name="username"
               placeholder="Choose Username"
               required>

        <input type="password"
               name="password"
               placeholder="Create Password"
               required>

        <button type="submit">Register</button>

    </form>

    <a href="login.html?role=customer">Already have an account? Login</a>

</div>

<footer>
    Sweet Crumbs Bakery Management System
</footer>

</body>
</html>
