
<?php
session_start();

// Check whether the customer is logged in
if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "customer") {
    header("Location: login.html");
    exit();
}
?>

<!DOCTYPE html>

<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">

```
<title>Sweet Crumbs Bakery - Customer</title>

<style>
    * {
        margin: 0;
        padding: 0;
        box-sizing: border-box;
        font-family: Arial, sans-serif;
    }

    body {
        background-color: #f8f3ed;
        color: #3d2b1f;
    }

    /* HEADER */

    header {
        background-color: #5a3825;
        color: white;
        padding: 20px 60px;
        display: flex;
        justify-content: space-between;
        align-items: center;
    }

    .logo {
        font-size: 26px;
        font-weight: bold;
    }

    nav a {
        color: white;
        text-decoration: none;
        margin-left: 25px;
        font-size: 16px;
    }

    nav a:hover {
        color: #e7c9a9;
    }

    /* HERO */

    .hero {
        text-align: center;
        padding: 60px 20px 40px;
    }

    .hero h1 {
        font-size: 38px;
        margin-bottom: 10px;
    }

    .hero p {
        font-size: 17px;
        color: #6b584b;
    }

    /* PRODUCTS */

    .products-section {
        padding: 30px 70px 50px;
    }

    .products-section h2,
    .orders-section h2 {
        text-align: center;
        font-size: 30px;
        margin-bottom: 40px;
    }

    .products {
        display: grid;
        grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
        gap: 25px;
    }

    .product-card {
        background: white;
        border-radius: 12px;
        padding: 25px;
        text-align: center;
        box-shadow: 0 4px 12px rgba(0,0,0,0.08);
        transition: 0.3s;
    }

    .product-card:hover {
        transform: translateY(-5px);
    }

    .product-card h3 {
        font-size: 21px;
        margin-bottom: 12px;
    }

    .price {
        color: #8b4f2b;
        font-size: 18px;
        font-weight: bold;
        margin-bottom: 10px;
    }

    .stock {
        color: #6b584b;
        margin-bottom: 15px;
        font-size: 14px;
    }

    .order-btn {
        background-color: #5a3825;
        color: white;
        border: none;
        padding: 11px 22px;
        border-radius: 6px;
        cursor: pointer;
        font-size: 15px;
    }

    .order-btn:hover {
        background-color: #7a4d32;
    }

    /* MY ORDERS */

    .orders-section {
        padding: 40px 70px 70px;
        background-color: #f1e8df;
    }

    .orders-container {
        max-width: 1000px;
        margin: auto;
    }

    .order-card {
        background: white;
        border-radius: 10px;
        padding: 20px;
        margin-bottom: 15px;
        box-shadow: 0 3px 10px rgba(0,0,0,0.06);
        display: flex;
        justify-content: space-between;
        align-items: center;
    }

    .order-details h3 {
        margin-bottom: 8px;
    }

    .order-details p {
        margin: 4px 0;
        color: #6b584b;
    }

    .order-status {
        background-color: #e7c9a9;
        color: #5a3825;
        padding: 8px 15px;
        border-radius: 20px;
        font-weight: bold;
    }

    .no-orders {
        text-align: center;
        color: #6b584b;
        font-size: 17px;
    }

    /* ORDER POPUP */

    .modal {
        display: none;
        position: fixed;
        z-index: 1000;
        left: 0;
        top: 0;
        width: 100%;
        height: 100%;
        background-color: rgba(0,0,0,0.55);
    }

    .modal-content {
        background-color: white;
        width: 400px;
        max-width: 90%;
        margin: 10% auto;
        padding: 30px;
        border-radius: 12px;
        position: relative;
    }

    .close {
        position: absolute;
        right: 20px;
        top: 15px;
        font-size: 28px;
        cursor: pointer;
        color: #5a3825;
    }

    .modal-content h2 {
        margin-bottom: 20px;
        text-align: center;
    }

    .selected-product {
        background-color: #f4ebe2;
        padding: 15px;
        border-radius: 8px;
        margin-bottom: 20px;
    }

    .selected-product p {
        margin: 5px 0;
    }

    label {
        display: block;
        margin-bottom: 8px;
        font-weight: bold;
    }

    input {
        width: 100%;
        padding: 12px;
        border: 1px solid #ccc;
        border-radius: 6px;
        margin-bottom: 20px;
        font-size: 15px;
    }

    .place-order-btn {
        width: 100%;
        background-color: #5a3825;
        color: white;
        border: none;
        padding: 13px;
        border-radius: 6px;
        font-size: 16px;
        cursor: pointer;
    }

    .place-order-btn:hover {
        background-color: #7a4d32;
    }

    /* FOOTER */

    footer {
        background-color: #5a3825;
        color: white;
        text-align: center;
        padding: 20px;
    }

    @media (max-width: 700px) {

        header {
            padding: 20px;
            flex-direction: column;
            gap: 15px;
        }

        nav a {
            margin: 0 8px;
        }

        .products-section,
        .orders-section {
            padding-left: 20px;
            padding-right: 20px;
        }

        .order-card {
            flex-direction: column;
            align-items: flex-start;
            gap: 15px;
        }

    }

</style>
```

</head>

<body>

```
<!-- HEADER -->

<header>
    <div class="logo">Sweet Crumbs Bakery</div>

            <nav>
        <a href="index.html">Home</a>
        <a href="#products">Products</a>
        <a href="#myOrders">My Orders</a>
    </nav>
</header>


<!-- HERO -->

<section class="hero">

    <h1>Welcome to Sweet Crumbs Bakery</h1>

    <p>Select your favorite bakery items and place your order easily.</p>

</section>


<!-- PRODUCTS -->

<section class="products-section" id="products">

    <h2>Our Bakery Products</h2>

    <div class="products" id="productsContainer">

    </div>

</section>


<!-- MY ORDERS -->

<section class="orders-section" id="myOrders">

    <h2>My Orders</h2>

    <div class="orders-container" id="ordersContainer">

        <p class="no-orders">
            No orders placed yet.
        </p>

    </div>

</section>


<!-- ORDER POPUP -->

<div id="orderModal" class="modal">

    <div class="modal-content">

        <span class="close" onclick="closeOrder()">&times;</span>

        <h2>Place Your Order</h2>

        <div class="selected-product">

            <p>
                <strong>Product:</strong>
                <span id="selectedProduct"></span>
            </p>

            <p>
                <strong>Price:</strong> Rs.
                <span id="selectedPrice"></span>
            </p>

        </div>

        <form onsubmit="placeOrder(event)">
    <label>Your Name</label>
    <input type="text" id="customerName" required placeholder="Enter your name" style="margin-bottom: 15px;">

    <label>Quantity</label>
    <input type="number" id="quantity" min="1" required placeholder="Enter quantity">

    <button type="submit" class="place-order-btn">Place Order</button>
</form>

    </div>

</div>


<!-- FOOTER -->

<footer>
    <p>Sweet Crumbs Bakery Management System</p>
</footer>
```
<script>

/* 1. Load Products */
async function loadProducts() {
    let container = document.getElementById("productsContainer");
    container.innerHTML = "";

    let response = await fetch("get_product.php");
    let products = await response.json();

    products.forEach(function(product) {
        container.innerHTML += `
            <div class="product-card">
                <h3>${product.product_name}</h3>
                <p class="price">Rs. ${product.price}</p>
                <p class="stock">Available Stock: ${product.quantity}</p>
                <button class="order-btn" onclick="openOrder('${product.product_id}', '${product.product_name}', ${product.price})">
                    Order Now
                </button>
            </div>
        `;
    });
}

/* 2. Handle Placing an Order */
let currentProductId = "";

function openOrder(id, name, price) {
    currentProductId = id;
    document.getElementById("selectedProduct").innerText = name;
    document.getElementById("selectedPrice").innerText = price;
    document.getElementById("orderModal").style.display = "block";
}

function closeOrder() {
    document.getElementById("orderModal").style.display = "none";
}

async function placeOrder(event) {
    event.preventDefault();

    let customerName = document.getElementById("customerName").value;
    let quantity = document.getElementById("quantity").value;

    let formData = new FormData();
    formData.append("customer_name", customerName);
    formData.append("product_id", currentProductId);
    formData.append("quantity", quantity);

    let response = await fetch("place_order.php", {
        method: "POST",
        body: formData
    });

    let result = await response.text();

    if (result.trim() === "success") {
        alert("Order Placed Successfully!");
        closeOrder();
        loadProducts(); 
        loadMyOrders(); 
        document.getElementById("customerName").value = ""; 
    } else {
        alert("Failed to place order: " + result);
    }
}

/* 3. Load Orders from Database into the "My Orders" section */
/* 3. Load Orders from Database into the "My Orders" section */
async function loadMyOrders() {
    let response = await fetch("get_orders.php");
    let orders = await response.json();

    let container = document.getElementById("ordersContainer");
    if (!container) return; 

    container.innerHTML = "";

    if (orders.length === 0) {
        container.innerHTML = "<p class='no-orders'>No orders placed yet.</p>";
        return;
    }

    orders.forEach(function(o) {
        // Only show Cancel button if Pending
        let cancelBtn = "";
        if (o.status === "Pending") {
            cancelBtn = `<button onclick="cancelOrder(${o.order_id})" style="background:#c0392b; color:white; border:none; padding:8px 12px; border-radius:4px; cursor:pointer; margin-top:10px;">Cancel Order</button>`;
        }

        // Color coding for the status
        let statusColor = "#e7c9a9"; // default brown
        let statusTextColor = "#5a3825";
        
        if (o.status === "Delivered") {
            statusColor = "#d4edda"; // green
            statusTextColor = "#155724";
        } else if (o.status === "Out for Delivery") {
            statusColor = "#cce5ff"; // blue
            statusTextColor = "#004085";
        } else if (o.status === "Pending") {
            statusColor = "#fff3cd"; // yellow
            statusTextColor = "#856404";
        }

        container.innerHTML += `
            <div class="order-card">
                <div class="order-details">
                    <h3>${o.product_name}</h3>
                    <p>Customer: ${o.customer_name}</p>
                    <p>Quantity: ${o.quantity}</p>
                    <p>Total: Rs. ${o.total}</p>
                    ${cancelBtn}
                </div>
                <div class="order-status" style="background: ${statusColor}; color: ${statusTextColor}; padding: 6px 12px; border-radius: 20px; font-weight: bold; font-size: 12px;">
                    ${o.status}
                </div>
            </div>
        `;
    });
}
/* 4. Cancel Order Function */
async function cancelOrder(orderId) {
    if (!confirm("Are you sure you want to cancel this order?")) return;

    let formData = new FormData();
    formData.append("order_id", orderId);

    let response = await fetch("cancel_order.php", {
        method: "POST",
        body: formData
    });

    let result = await response.text();

    if (result.trim() === "success") {
        alert("Order Cancelled Successfully!");
        loadMyOrders(); // Refresh the list
        loadProducts(); // Refresh stock
    } else {
        alert("Failed to cancel: " + result);
    }
}

/* Modal Close */
window.onclick = function(event) {
    let modal = document.getElementById("orderModal");
    if (event.target == modal) {
        closeOrder();
    }
};

/* Initial Load */
loadProducts();
loadMyOrders();

</script>

</body>
</html>
