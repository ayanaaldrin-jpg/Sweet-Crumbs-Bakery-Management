<?php
session_start();

if (!isset($_SESSION["user_id"]) || $_SESSION["role"] !== "delivery") {
    header("Location: login.html");
    exit();
}
?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Sweet Crumbs | Delivery Portal</title>

    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }

        body {
            font-family: Arial, sans-serif;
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

        .logo { font-size: 24px; font-weight: bold; }

        nav a {
            text-decoration: none;
            color: #3d2b22;
            margin-left: 28px;
            font-size: 15px;
        }

        nav a:hover { text-decoration: underline; }

        .container {
            max-width: 900px;
            margin: 40px auto;
            padding: 0 20px 60px;
        }

        .page-heading { text-align: center; margin-bottom: 35px; }
        .page-heading h1 { font-size: 36px; margin-bottom: 10px; }
        .page-heading p { color: #6d5a50; font-size: 16px; }

        .info-banner {
            background: #efe3d6;
            border-left: 4px solid #3d2b22;
            padding: 16px 20px;
            border-radius: 6px;
            margin-bottom: 25px;
            font-size: 14px;
            line-height: 1.6;
        }

        .card {
            background: white;
            border: 1px solid #eadfd5;
            border-radius: 10px;
            padding: 25px;
            margin-bottom: 25px;
            box-shadow: 0 4px 15px rgba(60, 40, 30, 0.05);
        }

        .card h2 {
            font-size: 20px;
            margin-bottom: 15px;
            border-bottom: 2px solid #f0e6dc;
            padding-bottom: 10px;
        }

        .order-item {
            display: flex;
            align-items: center;
            justify-content: space-between;
            padding: 15px 0;
            border-bottom: 1px solid #f3ebe3;
        }

        .order-item:last-child { border-bottom: none; }

        .order-info h4 { font-size: 16px; margin-bottom: 4px; }
        .order-info p { font-size: 13px; color: #6d5a50; }

        .status-badge {
            padding: 6px 12px;
            border-radius: 20px;
            font-size: 12px;
            font-weight: bold;
        }

        .badge-pending   { background: #fff3cd; color: #856404; }
        .badge-out       { background: #cce5ff; color: #004085; }
        .badge-delivered { background: #d4edda; color: #155724; }

        .btn-action {
            padding: 8px 16px;
            background: #3d2b22;
            color: white;
            border: none;
            border-radius: 5px;
            font-size: 13px;
            cursor: pointer;
            font-weight: bold;
        }

        .btn-action:hover { background: #594035; }

        footer {
            padding: 25px;
            text-align: center;
            background: #3d2b22;
            color: white;
            font-size: 14px;
        }

        @media (max-width: 768px) {
            header { padding: 0 20px; }
            .order-item { flex-direction: column; align-items: flex-start; gap: 10px; }
        }
    </style>
</head>
<body>

    <header>
        <div class="logo">Sweet Crumbs</div>
        <nav>
            <a href="index.html">Home</a>
            <a href="customer.html">Customer</a>
            <a href="admin.html">Admin</a>
            <a href="delivery.html">Delivery</a>
        </nav>
    </header>

    <div class="container">

        <div class="page-heading">
            <h1>Delivery Management Portal</h1>
            <p>Queue-Based Order Dispatch &amp; Status Tracking (FIFO)</p>
        </div>

        <div class="info-banner">
            <strong>Data Structure Flow (Queue):</strong> Orders placed by customers are queued in First-In-First-Out (FIFO) order. Deliveries follow the progression: <code>Pending</code> &rarr; <code>Out for Delivery</code> &rarr; <code>Delivered</code>.
        </div>

        <!-- ACTIVE DELIVERY QUEUE -->
        <div class="card">
            <h2>Active Delivery Queue</h2>
            <div id="deliveryList"></div>
        </div>

        <!-- PHASE 2 - GRAPH ROUTE MANAGEMENT -->
        <div class="card">
            <h2>Delivery Route Management</h2>

            <p style="font-size: 13px; color: #6d5a50; margin-bottom: 15px;">
                Delivery locations are represented as a graph.
                Select a traversal method to explore the delivery route.
            </p>

            <div style="background: #f8f3ed; padding: 20px; border-radius: 8px;
                 margin-bottom: 15px; font-family: monospace; line-height: 1.8;
                 font-size: 14px;">
                <strong>Delivery Graph (8 locations):</strong><br><br>
                Bakery ─── Main Market ─── Railway Station<br>
                &nbsp;&nbsp;│&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;│<br>
                &nbsp;&nbsp;│&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;└─── Residential Area<br>
                &nbsp;&nbsp;│<br>
                &nbsp;&nbsp;├─── City Center ─── Hospital<br>
                &nbsp;&nbsp;│<br>
                &nbsp;&nbsp;└─── Bus Stand ─── College
            </div>

            <button class="btn-action" onclick="showBFS()">BFS Traversal</button>
            <button class="btn-action" onclick="showDFS()">DFS Traversal</button>

            <div id="routeResult" style="margin-top: 20px; padding: 12px;
                 background: #f8f3ed; border-radius: 6px; display: none;"></div>
        </div>

        <!-- PHASE 4 - ALGORITHMS -->
        <div class="card">
            <h2>Phase 4: Algorithmic Problem Solving</h2>
            <p style="font-size: 13px; color: #6d5a50; margin-bottom: 15px;">
                Max delivery bag capacity: 6kg. Use Greedy or DP to maximize the value of the delivery.
            </p>

            <div style="margin-bottom: 20px;">
                <button class="btn-action" onclick="runGreedy()">Greedy (Fractional Knapsack)</button>
                <button class="btn-action" onclick="runDP()">DP (0/1 Knapsack)</button>
                <div id="knapsackResult" style="margin-top: 15px; padding: 12px; background: #f8f3ed; border-radius: 6px; font-family: monospace; font-size: 13px; display: none;"></div>
            </div>

            <hr style="border: 0; border-top: 1px solid #eadfd5; margin: 20px 0;">

            <h3 style="font-size: 16px; margin-bottom: 12px; color: #3d2b22;">Counter Placement (Backtracking)</h3>
            <button class="btn-action" onclick="runNQueens()">Solve N-Queens (N=4)</button>
            <div id="nqueensResult" style="margin-top: 15px; padding: 12px; background: #f8f3ed; border-radius: 6px; font-family: monospace; font-size: 13px; display: none;"></div>
        </div>

        <!-- RECENTLY COMPLETED -->
        <div class="card">
            <h2>Recently Completed Deliveries</h2>
            <div id="completedList"></div>
        </div>

    </div>

    <footer>
        © 2026 Sweet Crumbs | Delivery Portal
    </footer>

<script>
function showBFS() {
    let r = document.getElementById("routeResult");
    r.style.display = "block";
    r.innerHTML = `
        <strong>BFS Traversal:</strong>
        <p style="margin-top: 8px; font-family: monospace;">
            Bakery → Main Market → City Center → Bus Stand →
            Railway Station → Residential Area → Hospital → College → END
        </p>
        <p style="margin-top: 10px; font-size: 13px; color: #6d5a50;">
            BFS visits all neighbours of a node before going deeper.
        </p>
    `;
}

function showDFS() {
    let r = document.getElementById("routeResult");
    r.style.display = "block";
    r.innerHTML = `
        <strong>DFS Traversal:</strong>
        <p style="margin-top: 8px; font-family: monospace;">
            Bakery → Main Market → Railway Station →
            Residential Area → City Center → Hospital →
            Bus Stand → College → END
        </p>
        <p style="margin-top: 10px; font-size: 13px; color: #6d5a50;">
            DFS goes as deep as possible along each branch before backtracking.
        </p>
    `;
}

async function loadActiveDeliveries() {
    let response = await fetch("get_delivery_orders.php?status=active");
    let orders = await response.json();

    let container = document.getElementById("deliveryList");
    container.innerHTML = "";

    if (orders.length === 0) {
        container.innerHTML = "<p>No active orders at the moment.</p>";
        return;
    }

    orders.forEach(function(o) {
        let badge = "badge-pending";
        if (o.status === "Out for Delivery") badge = "badge-out";

        let nextBtn = "";
        if (o.status === "Pending") {
            nextBtn = `<button class="btn-action" onclick="updateStatus(${o.order_id}, 'Out for Delivery')">Dispatch</button>`;
        } else if (o.status === "Out for Delivery") {
            nextBtn = `<button class="btn-action" onclick="updateStatus(${o.order_id}, 'Delivered')">Mark Delivered</button>`;
        }

        container.innerHTML += `
            <div class="order-item">
                <div class="order-info">
                    <h4>Order #${o.order_id} • ${o.customer_name}</h4>
                    <p>${o.product_name} (Qty: ${o.quantity}) • Rs. ${o.total}</p>
                </div>
                <div><span class="status-badge ${badge}">${o.status}</span></div>
                <div>${nextBtn}</div>
            </div>
        `;
    });
}

async function loadCompletedDeliveries() {
    let response = await fetch("get_delivery_orders.php?status=delivered");
    let orders = await response.json();

    let container = document.getElementById("completedList");
    container.innerHTML = "";

    if (orders.length === 0) {
        container.innerHTML = "<p>No completed deliveries yet.</p>";
        return;
    }

    orders.forEach(function(o) {
        container.innerHTML += `
            <div class="order-item">
                <div class="order-info">
                    <h4>Order #${o.order_id} • ${o.customer_name}</h4>
                    <p>${o.product_name} (Qty: ${o.quantity}) • Rs. ${o.total}</p>
                </div>
                <div><span class="status-badge badge-delivered">Delivered</span></div>
                <div>
                    <span style="font-size: 12px; color: #27ae60; font-weight: bold;">Completed &#10004;</span>
                </div>
            </div>
        `;
    });
}

async function updateStatus(orderId, status) {
    let formData = new FormData();
    formData.append("order_id", orderId);
    formData.append("status", status);

    let response = await fetch("update_delivery.php", {
        method: "POST",
        body: formData
    });

    let result = await response.text();

    if (result.trim() === "success") {
        loadActiveDeliveries();
        loadCompletedDeliveries();
    } else {
        alert("Failed to update: " + result);
    }
}

function runGreedy() {
    let items = [
        {name: "Chocolate Cake", price: 450, weight: 2},
        {name: "Black Forest", price: 500, weight: 3},
        {name: "Bread", price: 50, weight: 1},
        {name: "Cookies", price: 120, weight: 1.5},
        {name: "Mysore Pak", price: 250, weight: 2.5}
    ];
    let capacity = 6.0;

    items.forEach(i => i.ratio = i.price / i.weight);
    items.sort((a, b) => b.ratio - a.ratio);

    let totalValue = 0;
    let remaining = capacity;
    let resultHTML = "<strong>Greedy (Fractional) Selection:</strong><br>";

    for (let i = 0; i < items.length; i++) {
        if (remaining >= items[i].weight) {
            totalValue += items[i].price;
            remaining -= items[i].weight;
            resultHTML += `✔ ${items[i].name} (100%)<br>`;
        } else {
            let fraction = remaining / items[i].weight;
            totalValue += items[i].price * fraction;
            remaining = 0;
            resultHTML += `✔ ${items[i].name} (${(fraction*100).toFixed(0)}%)<br>`;
            break;
        }
    }
    resultHTML += `<br><span style="color:green; font-weight:bold;">Total Value: Rs. ${totalValue.toFixed(2)}</span>`;
    
    let box = document.getElementById("knapsackResult");
    box.style.display = "block";
    box.innerHTML = resultHTML;
}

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

    let w = W;
    let resultHTML = "<strong>DP (0/1) Selection:</strong><br>";
    for (let i = n; i > 0; i--) {
        if (dp[i][w] !== dp[i - 1][w]) {
            resultHTML += `✔ ${names[i - 1]} (Rs. ${val[i - 1]})<br>`;
            w -= wt[i - 1];
        }
    }
    resultHTML += `<br><span style="color:green; font-weight:bold;">Max Total Value: Rs. ${dp[n][W]}</span>`;
    
    let box = document.getElementById("knapsackResult");
    box.style.display = "block";
    box.innerHTML = resultHTML;
}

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
                board[row][col] = '.';
            }
        }
    }

    solve(0);

    let resultHTML = `<strong>N-Queens (N=4) Solutions:</strong><br><br>`;
    resultHTML += solutions.map((s, i) => `<u>Solution ${i+1}</u>:<br>${s}<br>`).join('<br>');
    
    let box = document.getElementById("nqueensResult");
    box.style.display = "block";
    box.innerHTML = resultHTML;
}

// Initial Load
loadActiveDeliveries();
loadCompletedDeliveries();
</script>
</body>
</html>