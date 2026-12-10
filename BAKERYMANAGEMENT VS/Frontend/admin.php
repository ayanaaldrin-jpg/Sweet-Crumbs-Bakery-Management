

<?php
session_start();

if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "admin") {
    header("Location: login.html");
    exit();
}
?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Sweet Crumbs | Admin Portal</title>

    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
            font-family: Arial, sans-serif;
        }

        body {
            background: #f8f3ed;
            color: #3d2b22;
        }

        header {
            height: 75px;
            background: #fffaf5;
            border-bottom: 1px solid #eadfd5;
            display: flex;
            align-items: center;
            justify-content: space-between;
            padding: 0 60px;
        }

        .logo {
            font-size: 24px;
            font-weight: bold;
        }

        nav a {
            text-decoration: none;
            color: #3d2b22;
            margin-left: 28px;
            font-size: 15px;
        }

        nav a:hover {
            text-decoration: underline;
        }

        .container {
            max-width: 1000px;
            margin: 40px auto;
            padding: 0 20px 60px;
        }

        .page-heading {
            text-align: center;
            margin-bottom: 35px;
        }

        .page-heading h1 {
            font-size: 36px;
            margin-bottom: 10px;
        }

        .page-heading p {
            color: #6d5a50;
            font-size: 16px;
        }

        .admin-grid {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 25px;
            margin-bottom: 30px;
        }

        .card, .table-card {
            background: white;
            border: 1px solid #eadfd5;
            border-radius: 10px;
            padding: 25px;
            box-shadow: 0 4px 15px rgba(60, 40, 30, 0.05);
        }

        .card h2, .table-card h2 {
            font-size: 20px;
            margin-bottom: 18px;
        }

        .form-group {
            margin-bottom: 14px;
        }

        label {
            display: block;
            margin-bottom: 6px;
            font-weight: bold;
            font-size: 14px;
        }

        input {
            width: 100%;
            padding: 10px;
            border: 1px solid #d8c9bd;
            border-radius: 5px;
            font-size: 14px;
        }

        .btn {
            width: 100%;
            padding: 12px;
            background: #3d2b22;
            color: white;
            border: none;
            border-radius: 5px;
            font-weight: bold;
            cursor: pointer;
        }

        .btn:hover {
            background: #594035;
        }

        .btn-action {
            padding: 10px 18px;
            background: #3d2b22;
            color: white;
            border: none;
            border-radius: 5px;
            font-size: 13px;
            cursor: pointer;
            font-weight: bold;
            margin-right: 8px;
            margin-bottom: 8px;
        }

        .btn-action:hover {
            background: #594035;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            text-align: left;
        }

        th, td {
            padding: 12px 14px;
            border-bottom: 1px solid #eadfd5;
            font-size: 14px;
        }

        th {
            background: #f8f3ed;
        }

        footer {
            padding: 25px;
            text-align: center;
            background: #3d2b22;
            color: white;
            font-size: 14px;
        }

        @media (max-width: 768px) {
            .admin-grid {
                grid-template-columns: 1fr;
            }

            header {
                padding: 0 20px;
            }
        }
    </style>
</head>

<body>

<header>
    <div class="logo">Sweet Crumbs</div>
    <nav>
        <a href="index.html">Home</a>
        <a href="customer.html">Customer</a>
        <a href="admin.php">Admin</a>
        <a href="delivery.html">Delivery</a>
    </nav>
</header>

<div class="container">

    <div class="page-heading">
        <h1>Admin Dashboard</h1>
        <p>Manage Bakery Inventory, Product Expiries &amp; Order Operations</p>
    </div>

    <div class="admin-grid">

        <div class="card">
            <h2>Add Product</h2>

            <form id="productForm">
                <div class="form-group">
                    <label>Product Name</label>
                    <input type="text" id="pName" required>
                </div>

                <div class="form-group">
                    <label>Price (Rs.)</label>
                    <input type="number" id="pPrice" required>
                </div>

                <div class="form-group">
                    <label>Stock Quantity</label>
                    <input type="number" id="pQty" required>
                </div>

                <div class="form-group">
                    <label>Expiry Date</label>
                    <input type="date" id="pExp" required>
                </div>

                <button type="submit" class="btn">Save Product</button>
            </form>
        </div>

        <div class="card">
            <h2>Expiry Date Alerts</h2>
            <p style="font-size: 13px; color: #6d5a50;">
                Products are displayed based on their expiry information.
            </p>
            <br>
            <table>
                <thead>
                    <tr><th>Product</th><th>Expiry</th></tr>
                </thead>
                <tbody id="expiryTable"></tbody>
            </table>
        </div>

    </div>

    <!-- PHASE 3 — SEARCHING & SORTING -->

    <div class="card" style="margin-bottom: 30px;">
        <h2>Phase 3 — Searching &amp; Sorting</h2>
        <p style="font-size: 13px; color: #6d5a50; margin-bottom: 20px;">
            Linear Search &bull; Binary Search &bull; Merge Sort — running on live data from MySQL.
        </p>

        <div style="background: #f8f3ed; padding: 20px; border-radius: 8px; margin-bottom: 20px;">
            <h3 style="font-size: 16px; margin-bottom: 12px;">Search Product</h3>

            <div class="form-group">
                <label>Product ID</label>
                <input type="number" id="searchProductId" placeholder="Enter Product ID">
            </div>

            <button class="btn-action" onclick="linearSearchById()">Linear Search</button>
            <button class="btn-action" onclick="binarySearchById()">Binary Search</button>

            <div id="searchResult" style="margin-top: 15px;"></div>
        </div>

        <div style="background: #f8f3ed; padding: 20px; border-radius: 8px;">
            <h3 style="font-size: 16px; margin-bottom: 12px;">Sort Products</h3>

            <button class="btn-action" onclick="sortProductsBy('price')">Sort by Price</button>
            <button class="btn-action" onclick="sortProductsBy('product_id')">Sort by Product ID</button>
            <button class="btn-action" onclick="sortProductsBy('expiry_date')">Sort by Expiry Date</button>
            <button class="btn-action" onclick="resetSort()">Reset</button>

            <div id="sortInfo" style="margin-top: 15px; padding: 10px 14px;
                 background: white; border-radius: 6px; font-size: 13px;
                 display: none;"></div>
        </div>
    </div>
    <div class="table-card" style="margin-bottom: 30px;">
    <h2>Active Orders (From Database)</h2>
    <table>
        <thead>
            <tr>
                <th>Order ID</th>
                <th>Customer</th>
                <th>Product</th>
                <th>Qty</th>
                <th>Total</th>
                <th>Status</th>
            </tr>
        </thead>
        <tbody id="ordersTable"></tbody>
    </table>
</div>
    
    <!-- PHASE 2 — BINARY TREE -->

    <div class="card" style="margin-bottom: 30px;">
        <h2>Product Tree &amp; Traversals</h2>
        <p style="font-size: 13px; color: #6d5a50;">
            Bakery products are organized in a binary tree. Select a traversal method to explore.
        </p>
        <br>

        <div style="background: #f8f3ed; padding: 20px; border-radius: 8px;
             text-align: center; font-family: monospace; line-height: 1.8;">
<pre style="margin: 0; font-size: 14px;">
             Chocolate Cake (1)
              /            \
             /              \
 Black Forest Cake (2)      Bread (3)
       /       \            /       \
 Cookies (4) Donut (5) Croissant (6) Muffin (7)
</pre>
        </div>

        <br>

        <button class="btn-action" onclick="showInorder()">Inorder Traversal</button>
        <button class="btn-action" onclick="showPreorder()">Preorder Traversal</button>
        <button class="btn-action" onclick="showPostorder()">Postorder Traversal</button>

        <div id="treeResult" style="margin-top: 20px; padding: 12px;
             background: #f8f3ed; border-radius: 6px; display: none;"></div>
    </div>

    <div class="table-card">
        <h2>Current Bakery Inventory</h2>
        <table>
            <thead>
                <tr>
                    <th>ID</th>
                    <th>Product Name</th>
                    <th>Price (Rs.)</th>
                    <th>Quantity</th>
                    <th>Expiry Date</th>
                    <th>Action</th>
                </tr>
            </thead>
            <tbody id="inventoryTable"></tbody>
        </table>
    </div>

</div>

<footer>Sweet Crumbs | Admin Portal</footer>

<script>

/* ============================================================
   DATA LOADING
============================================================ */

async function getProducts() {
    try {
        let response = await fetch("admin_get_products.php");
        return await response.json();
    } catch (error) {
        console.error("Error loading products:", error);
        return [];
    }
}


/* ============================================================
   PHASE 3 — SEARCHING ALGORITHMS
============================================================ */

let currentProducts = [];

/* Linear Search — O(n) */
function linearSearch(arr, targetId) {
    for (let i = 0; i < arr.length; i++) {
        if (String(arr[i].product_id) === String(targetId)) {
            return i;
        }
    }
    return -1;
}

/* Binary Search — O(log n), requires sorted-by-id data */
function binarySearch(arr, targetId) {
    let low = 0;
    let high = arr.length - 1;

    while (low <= high) {
        let mid = Math.floor((low + high) / 2);
        let midId = parseInt(arr[mid].product_id);

        if (midId === parseInt(targetId)) return mid;
        if (midId < parseInt(targetId))   low  = mid + 1;
        else                               high = mid - 1;
    }
    return -1;
}


/* ============================================================
   PHASE 3 — SORTING ALGORITHM (Merge Sort)
============================================================ */

function mergeSort(arr, compareFn) {
    if (arr.length <= 1) return arr;

    const mid   = Math.floor(arr.length / 2);
    const left  = mergeSort(arr.slice(0, mid), compareFn);
    const right = mergeSort(arr.slice(mid),     compareFn);

    return merge(left, right, compareFn);
}

function merge(left, right, compareFn) {
    let result = [];
    let i = 0, j = 0;

    while (i < left.length && j < right.length) {
        if (compareFn(left[i], right[j]) <= 0) result.push(left[i++]);
        else                                    result.push(right[j++]);
    }

    while (i < left.length)  result.push(left[i++]);
    while (j < right.length) result.push(right[j++]);

    return result;
}


/* ============================================================
   SEARCH ACTIONS
============================================================ */

async function linearSearchById() {
    let id  = document.getElementById("searchProductId").value.trim();
    let box = document.getElementById("searchResult");

    if (id === "") {
        box.innerHTML = "<p>Please enter a Product ID.</p>";
        return;
    }

    let products = await getProducts();
    currentProducts = products;

    let idx = linearSearch(products, id);

    if (idx !== -1) {
        box.innerHTML = renderFoundCard(products[idx], "Linear Search");
    } else {
        box.innerHTML = "<p>Product not found (Linear Search).</p>";
    }
}

async function binarySearchById() {
    let id  = document.getElementById("searchProductId").value.trim();
    let box = document.getElementById("searchResult");

    if (id === "") {
        box.innerHTML = "<p>Please enter a Product ID.</p>";
        return;
    }

    let products = await getProducts();
    currentProducts = products;

    /* Binary Search needs sorted-by-id data */
    let sorted = mergeSort(
        [...products],
        (a, b) => parseInt(a.product_id) - parseInt(b.product_id)
    );

    let idx = binarySearch(sorted, id);

    if (idx !== -1) {
        box.innerHTML = renderFoundCard(sorted[idx], "Binary Search (on sorted data)");
    } else {
        box.innerHTML = "<p>Product not found (Binary Search).</p>";
    }
}

function renderFoundCard(product, method) {
    return `
        <div style="border: 1px solid #eadfd5; padding: 15px;
                    border-radius: 8px; background: white;">
            <strong>Product Found — ${method}</strong>
            <p>Product ID   : ${product.product_id}</p>
            <p>Product Name : ${product.product_name}</p>
            <p>Price        : Rs. ${product.price}</p>
            <p>Quantity     : ${product.quantity}</p>
            <p>Expiry Date  : ${product.expiry_date}</p>
        </div>
    `;
}


/* ============================================================
   SORT ACTIONS
============================================================ */

async function sortProductsBy(field) {

    if (currentProducts.length === 0) {
        currentProducts = await getProducts();
    }

    let compareFn;

    if (field === "price") {
        compareFn = (a, b) => parseFloat(a.price) - parseFloat(b.price);
    } else if (field === "product_id") {
        compareFn = (a, b) => parseInt(a.product_id) - parseInt(b.product_id);
    } else if (field === "expiry_date") {
        compareFn = (a, b) => new Date(a.expiry_date) - new Date(b.expiry_date);
    }

    let sorted = mergeSort([...currentProducts], compareFn);

    renderInventory(sorted);

    const labels = {
        price:       "Price (lowest → highest)",
        product_id:  "Product ID (ascending)",
        expiry_date: "Expiry Date (earliest first)"
    };

    showSortInfo(`Sorted by <strong>${labels[field]}</strong> using Merge Sort.`);
}

async function resetSort() {
    currentProducts = await getProducts();
    renderInventory(currentProducts);
    showSortInfo("Inventory restored to original database order.");
}

function showSortInfo(html) {
    let box = document.getElementById("sortInfo");
    box.style.display = "block";
    box.innerHTML = html;
}


/* ============================================================
   SHARED RENDERER
============================================================ */

function renderInventory(products) {

    let inventoryTable = document.getElementById("inventoryTable");
    let expiryTable    = document.getElementById("expiryTable");

    inventoryTable.innerHTML = "";
    expiryTable.innerHTML = "";

    products.forEach(function(product) {

        inventoryTable.innerHTML += `
            <tr>
                <td>${product.product_id}</td>
                <td>${product.product_name}</td>
                <td>${product.price}</td>
                <td>${product.quantity}</td>
                <td>${product.expiry_date}</td>
                <td>
                    <button onclick="deleteProduct(${product.product_id})">Delete</button>
                </td>
            </tr>
        `;

        expiryTable.innerHTML += `
            <tr>
                <td>${product.product_name}</td>
                <td>${product.expiry_date}</td>
            </tr>
        `;
    });
}


/* ============================================================
   DISPLAY / DELETE / ADD
============================================================ */

async function displayProducts() {
    currentProducts = await getProducts();
    renderInventory(currentProducts);
}
async function displayOrders() {
    let response = await fetch("admin_get_orders.php");
    let orders = await response.json();

    let table = document.getElementById("ordersTable");
    table.innerHTML = "";

    if (orders.length === 0) {
        table.innerHTML = `<tr><td colspan="6" style="text-align:center;">No orders yet</td></tr>`;
        return;
    }

    orders.forEach(function(o) {
        table.innerHTML += `
            <tr>
                <td>${o.order_id}</td>
                <td>${o.customer_name}</td>
                <td>${o.product_name}</td>
                <td>${o.quantity}</td>
                <td>Rs. ${o.total}</td>
                <td>${o.status}</td>
            </tr>
        `;
    });
}
async function deleteProduct(productId) {
    if (!confirm("Are you sure you want to delete this product?")) return;

    let formData = new FormData();
    formData.append("product_id", productId);

    try {
        let response = await fetch("delete_product.php", {
            method: "POST",
            body: formData
        });
        let result = await response.text();

        if (result.trim() === "success") {
            alert("Product Deleted Successfully!");
            displayProducts();
        } else {
            alert("Failed to delete product.");
            console.log(result);
        }
    } catch (error) {
        alert("Error connecting to server.");
        console.error(error);
    }
}

document.getElementById("productForm")
.addEventListener("submit", async function(event) {

    event.preventDefault();

    let name     = document.getElementById("pName").value;
    let price    = document.getElementById("pPrice").value;
    let quantity = document.getElementById("pQty").value;
    let expiry   = document.getElementById("pExp").value;

    let formData = new FormData();
    formData.append("name", name);
    formData.append("price", price);
    formData.append("quantity", quantity);
    formData.append("expiry", expiry);

    try {
        let response = await fetch("add_product.php", {
            method: "POST",
            body: formData
        });
        let result = await response.text();

        if (result.trim() === "success") {
            alert("Product Added Successfully!");
            document.getElementById("productForm").reset();
            displayProducts();
        } else {
            alert("Failed to add product.");
            console.log(result);
        }
    } catch (error) {
        alert("Error connecting to server.");
        console.error(error);
    }
});


/* ============================================================
   PHASE 2 — TREE TRAVERSALS
============================================================ */

function showInorder() {
    let r = document.getElementById("treeResult");
    r.style.display = "block";
    r.innerHTML = `
        <strong>Inorder Traversal:</strong>
        <p style="margin-top: 8px;">
            Cookies (4) → Black Forest Cake (2) → Donut (5) →
            Chocolate Cake (1) → Croissant (6) → Bread (3) → Muffin (7)
        </p>`;
}

function showPreorder() {
    let r = document.getElementById("treeResult");
    r.style.display = "block";
    r.innerHTML = `
        <strong>Preorder Traversal:</strong>
        <p style="margin-top: 8px;">
            Chocolate Cake (1) → Black Forest Cake (2) → Cookies (4) →
            Donut (5) → Bread (3) → Croissant (6) → Muffin (7)
        </p>`;
}

function showPostorder() {
    let r = document.getElementById("treeResult");
    r.style.display = "block";
    r.innerHTML = `
        <strong>Postorder Traversal:</strong>
        <p style="margin-top: 8px;">
            Cookies (4) → Donut (5) → Black Forest Cake (2) →
            Croissant (6) → Muffin (7) → Bread (3) → Chocolate Cake (1)
        </p>`;
}


/* ============================================================
   INITIAL LOAD
============================================================ */


// 2. DP 0/1 Knapsack
function runDP() {
    let val  = [450, 500, 50, 120, 250];
    let wt   = [2, 3, 1, 2, 3];
    let names= ["Chocolate Cake", "Black Forest", "Bread", "Cookies", "Mysore Pak"];
    let W = 6;
    let n = val.length;

    let dp = Array(n + 1).fill().map(() => Array(W + 1).fill(0));

    for (let i = 1; i <= n; i++) {
        for (let w = 0; w <= W; w++) {
            if (wt[i - 1] <= w) {
                dp[i][w] = Math.max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // Backtrack to find items
    let w = W;
    let resultHTML = "<strong>DP (0/1) Selection:</strong><br>";
    for (let i = n; i > 0; i--) {
        if (dp[i][w] !== dp[i - 1][w]) {
            resultHTML += `✔ ${names[i - 1]} (Rs. ${val[i - 1]})<br>`;
            w -= wt[i - 1];
        }
    }
    resultHTML += `<br><span style="color:green; font-weight:bold;">Max Total Value: Rs. ${dp[n][W]}</span>`;
    document.getElementById("knapsackResult").innerHTML = resultHTML;
}

// 3. Backtracking N-Queens (N=4)
function runNQueens() {
    let n = 4;
    let board = Array(n).fill().map(() => Array(n).fill('.'));
    let solutions = [];

    function isSafe(row, col) {
        for (let i = 0; i < row; i++) if (board[i][col] === 'Q') return false;
        for (let i = row, j = col; i >= 0 && j >= 0; i--, j--) if (board[i][j] === 'Q') return false;
        for (let i = row, j = col; i >= 0 && j < n; i--, j++) if (board[i][j] === 'Q') return false;
        return true;
    }

    function solve(row) {
        if (row === n) {
            solutions.push(board.map(r => r.join(' ')).join('<br>'));
            return;
        }
        for (let col = 0; col < n; col++) {
            if (isSafe(row, col)) {
                board[row][col] = 'Q';
                solve(row + 1);
                board[row][col] = '.'; // Backtrack
            }
        }
    }

    solve(0);

    let resultHTML = `<strong>N-Queens (N=4) Solutions:</strong><br><br>`;
    resultHTML += solutions.map((s, i) => `<u>Solution ${i+1}</u>:<br>${s}<br>`).join('<br>');
    
    document.getElementById("nqueensResult").innerHTML = resultHTML;
}
displayProducts();
displayOrders();
</script>

</body>
</html>