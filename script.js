/* =========================
   GLOBAL VARIABLES
========================= */
let cart = [];
let total = 0;
let orders = [];

/* =========================
   ADD TO CART
========================= */
function addToCart(name, price) {
    cart.push({ name, price });
    total += price;
    updateCart();

    showToast("🛒 " + name + " added!");
}

/* =========================
   UPDATE CART UI
========================= */
function updateCart() {
    let cartList = document.getElementById("cartItems");
    let totalBox = document.getElementById("total");

    if (!cartList || !totalBox) return;

    cartList.innerHTML = "";

    cart.forEach((item, index) => {
        let li = document.createElement("li");
        li.innerHTML = `
            ${item.name} - ₹${item.price}
            <button onclick="removeItem(${index})">❌</button>
        `;
        cartList.appendChild(li);
    });

    totalBox.innerText = total;
}

/* =========================
   REMOVE ITEM
========================= */
function removeItem(index) {
    total -= cart[index].price;
    cart.splice(index, 1);
    updateCart();

    showToast("❌ Item removed");
}

/* =========================
   CHECKOUT + PAYMENT
========================= */
function checkout() {
    if (cart.length === 0) {
        alert("⚠️ Cart is empty!");
        return;
    }

    let upi = prompt("Enter UPI ID (example: name@upi)");

    if (!upi) {
        alert("❌ Payment cancelled");
        return;
    }

    let orderId = "ORD" + Math.floor(Math.random() * 100000);

    orders.push({
        id: orderId,
        items: [...cart],
        status: "Preparing 🍰"
    });

    alert("✅ Payment Successful!\nOrder ID: " + orderId);

    cart = [];
    total = 0;
    updateCart();
}

/* =========================
   ORDER TRACKING
========================= */
function trackOrder() {
    let input = document.getElementById("orderId").value;
    let statusBox = document.getElementById("status");

    let found = orders.find(order => order.id === input);

    if (found) {
        statusBox.innerText = "📦 Status: " + found.status;
    } else {
        statusBox.innerText = "❌ Order not found";
    }
}

/* =========================
   ADMIN PANEL
========================= */
function showOrders() {
    let list = document.getElementById("orders");
    list.innerHTML = "";

    orders.forEach(order => {
        let li = document.createElement("li");
        li.innerText = `${order.id} - ${order.items.length} items`;
        list.appendChild(li);
    });
}

/* =========================
   DARK MODE
========================= */
function toggleDarkMode() {
    document.body.classList.toggle("dark-mode");
}

/* =========================
   SMOOTH SCROLL
========================= */
function scrollToSection(id) {
    document.getElementById(id).scrollIntoView({
        behavior: "smooth"
    });
}

/* =========================
   FORM HANDLING
========================= */
function submitOrder(event) {
    event.preventDefault();
    showToast("🎂 Custom Cake Ordered!");
}

function sendMessage(event) {
    event.preventDefault();
    showToast("📩 Message Sent!");
}

/* =========================
   TOAST NOTIFICATION (COOL UI)
========================= */
function showToast(message) {
    let toast = document.createElement("div");
    toast.innerText = message;

    toast.style.position = "fixed";
    toast.style.bottom = "20px";
    toast.style.right = "20px";
    toast.style.background = "#ff4d79";
    toast.style.color = "white";
    toast.style.padding = "10px 15px";
    toast.style.borderRadius = "10px";
    toast.style.boxShadow = "0 5px 15px rgba(0,0,0,0.3)";
    toast.style.zIndex = "999";

    document.body.appendChild(toast);

    setTimeout(() => {
        toast.remove();
    }, 2000);
}

/* =========================
   PAGE LOAD ANIMATION
========================= */
window.onload = function () {
    document.body.classList.add("fade-in");
};