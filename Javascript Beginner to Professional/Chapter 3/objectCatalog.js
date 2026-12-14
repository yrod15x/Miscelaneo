/* Implement a data structure for a product catalog and create queries
to retrieve data. */

let inventory = [];
let item1 = {
    name : "mase",
    model: Math.floor(Math.random() * 1000) + 1,
    cost: Math.floor(Math.random() * 1000) + 10,
    quantity: Math.floor(Math.random() * 100) + 1
};

let item2 = {
    name : "laptop",
    model: Math.floor(Math.random() * 1000) + 1,
    cost: Math.floor(Math.random() * 1000) + 10,
    quantity: Math.floor(Math.random() * 100) + 1
};

let item3 = {
    name : "sword",
    model: Math.floor(Math.random() * 1000) + 1,
    cost: Math.floor(Math.random() * 1000) + 10,
    quantity: Math.floor(Math.random() * 100) + 1
};

inventory.push(item1, item2, item3);

for(let it of inventory){
    console.log(`There are ${it.quantity} ${it.name}(s) from model ${it.model}`);
}

console.log(inventory);