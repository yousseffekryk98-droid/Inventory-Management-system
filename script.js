console.log('📘 script.js LOADING...');

// =========================================
// GLOBAL STATE
// =========================================
window.inventory = [];

// Load from localStorage
function loadData() {
    try {
        const saved = localStorage.getItem('inventory');
        if (saved) {
            window.inventory = JSON.parse(saved);
        }
    } catch (e) {
        console.error('Load error:', e);
    }
    console.log('Loaded inventory:', window.inventory);
}

// Save to localStorage
function saveData() {
    localStorage.setItem('inventory', JSON.stringify(window.inventory));
    console.log('Saved inventory:', window.inventory);
}

// Load on script start
loadData();

// =========================================
// TAB SWITCHING
// =========================================
window.switchTab = function(tabName, btn) {
    console.log('TAB SWITCH:', tabName);
    
    // Hide all
    document.querySelectorAll('.tab-content').forEach(t => t.classList.remove('active'));
    document.querySelectorAll('.tab-button').forEach(b => b.classList.remove('active'));
    
    // Show selected
    const tab = document.getElementById(tabName);
    if (tab) tab.classList.add('active');
    if (btn) btn.classList.add('active');
    
    if (tabName === 'display') {
        refreshDisplay();
    }
};

// =========================================
// ADD ITEM
// =========================================
window.addItem = function() {
    console.log('ADD ITEM: CLICKED');
    
    const idVal = document.getElementById('add-id').value;
    const nameVal = document.getElementById('add-name').value;
    const qtyVal = document.getElementById('add-quantity').value;
    const priceVal = document.getElementById('add-price').value;
    
    // Validate
    if (!idVal || !nameVal || !qtyVal || !priceVal) {
        alert('FILL ALL FIELDS');
        return;
    }
    
    const id = parseInt(idVal);
    const qty = parseInt(qtyVal);
    const price = parseFloat(priceVal);
    const name = nameVal.trim();
    
    if (id <= 0) { alert('ID > 0'); return; }
    if (qty < 0) { alert('QTY >= 0'); return; }
    if (price < 0) { alert('PRICE >= 0'); return; }
    
    // Duplicate check
    if (window.inventory.find(x => x.id === id)) {
        alert('ID EXISTS');
        return;
    }
    if (window.inventory.find(x => x.name === name)) {
        alert('NAME EXISTS');
        return;
    }
    
    // Add
    window.inventory.push({id, name, quantity: qty, price});
    saveData();
    
    alert('ADDED!\nID:' + id + '\nName:' + name + '\nQty:' + qty + '\nPrice:$' + price.toFixed(2));
    document.getElementById('add-id').value = '';
    document.getElementById('add-name').value = '';
    document.getElementById('add-quantity').value = '';
    document.getElementById('add-price').value = '';
    
    console.log('ITEM ADDED, INVENTORY:', window.inventory);
};

// =========================================
// DISPLAY
// =========================================
function refreshDisplay() {
    console.log('DISPLAY: REFRESH');
    
    const tbody = document.getElementById('inventory-tbody');
    if (!tbody) {
        console.error('NO TBODY');
        return;
    }
    
    if (window.inventory.length === 0) {
        tbody.innerHTML = '<tr><td colspan="5">Empty</td></tr>';
        return;
    }
    
    let html = '';
    window.inventory.forEach(item => {
        html += '<tr><td>' + item.id + '</td><td>' + item.name + '</td><td>' + item.quantity + '</td><td>$' + item.price.toFixed(2) + '</td><td>$' + (item.quantity * item.price).toFixed(2) + '</td></tr>';
    });
    
    tbody.innerHTML = html;
}

// =========================================
// SEARCH
// =========================================
window.searchItem = function() {
    console.log('SEARCH: CLICKED');
    
    const type = document.querySelector('input[name="search-type"]:checked').value;
    const resultDiv = document.getElementById('search-result');
    let result = null;
    
    if (type === 'id') {
        result = window.inventory.find(x => x.id === parseInt(document.getElementById('search-id').value));
    } else {
        result = window.inventory.find(x => x.name === document.getElementById('search-name').value.trim());
    }
    
    if (result) {
        resultDiv.className = 'search-result found';
        resultDiv.innerHTML = '<h3>FOUND</h3><p>ID:' + result.id + ' Name:' + result.name + ' Qty:' + result.quantity + ' Price:$' + result.price.toFixed(2) + '</p>';
    } else {
        resultDiv.className = 'search-result not-found';
        resultDiv.innerHTML = '<h3>NOT FOUND</h3>';
    }
};

// =========================================
// UPDATE
// =========================================
window.findItemToUpdate = function() {
    const id = parseInt(document.getElementById('update-id').value);
    const item = window.inventory.find(x => x.id === id);
    
    if (!item) {
        alert('NOT FOUND');
        return;
    }
    
    document.getElementById('update-form').classList.remove('hidden');
    document.getElementById('update-message').textContent = 'Found: ' + item.name;
};

window.updateItem = function() {
    const id = parseInt(document.getElementById('update-id').value);
    const choice = document.getElementById('update-choice').value;
    const item = window.inventory.find(x => x.id === id);
    
    if (!item) {
        alert('NOT FOUND');
        return;
    }
    
    if (choice === 'quantity' || choice === 'both') {
        item.quantity = parseInt(document.getElementById('new-quantity').value);
    }
    if (choice === 'price' || choice === 'both') {
        item.price = parseFloat(document.getElementById('new-price').value);
    }
    
    saveData();
    document.getElementById('update-message').textContent = 'UPDATED';
    console.log('UPDATED:', item);
};

window.hideUpdateForm = function() {
    document.getElementById('update-form').classList.add('hidden');
    document.getElementById('update-id').value = '';
    document.getElementById('new-quantity').value = '';
    document.getElementById('new-price').value = '';
};

// =========================================
// VALUE
// =========================================
window.calculateTotalValue = function() {
    let total = 0;
    window.inventory.forEach(x => total += x.quantity * x.price);
    
    document.getElementById('total-items').textContent = window.inventory.length;
    document.getElementById('total-value').textContent = '$' + total.toFixed(2);
    
    console.log('TOTAL:', total);
};

// =========================================
// SAVE FILE
// =========================================
window.saveToFile = function() {
    if (window.inventory.length === 0) {
        alert('EMPTY');
        return;
    }
    
    let csv = 'ID,Name,Quantity,Price,Total\n';
    window.inventory.forEach(x => {
        csv += x.id + ',"' + x.name + '",' + x.quantity + ',' + x.price.toFixed(2) + ',' + (x.quantity * x.price).toFixed(2) + '\n';
    });
    
    const blob = new Blob([csv], {type: 'text/csv'});
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = 'inventory.csv';
    a.click();
    URL.revokeObjectURL(url);
    
    document.getElementById('file-message').textContent = 'SAVED';
};

// =========================================
// INIT
// =========================================
document.addEventListener('DOMContentLoaded', function() {
    console.log('DOM READY');
    calculateTotalValue();
    
    // Update choice handler
    const updateChoice = document.getElementById('update-choice');
    if (updateChoice) {
        updateChoice.addEventListener('change', function() {
            const qtyField = document.getElementById('quantity-field');
            const priceField = document.getElementById('price-field');
            const choice = this.value;
            qtyField.style.display = (choice === 'price') ? 'none' : 'block';
            priceField.style.display = (choice === 'quantity') ? 'none' : 'block';
        });
    }
});

console.log('📘 script.js LOADED OK');
