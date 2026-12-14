let inches = Math.floor(Math.random(12, 50) * 50);
let pounds = Math.floor(Math.random(1, 200) * 200);

let centimeters = inches * 2.54;
let kilos = pounds * 2.2046

let bmi = kilos / (centimeters * 100)**2;

console.log(`The BMI for ${inches} inches and ${pounds} pounds is ${bmi}`);