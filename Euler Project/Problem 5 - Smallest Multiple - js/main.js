/* function getFactores(num){
    let factores = {};
    let fact = 2;
    let powers = 0;
    while(num > 0 && fact <= num){
        if(num % fact === 0){
            powers++; 
            factores[fact] = powers;
            num /= fact;
        }
        else{
            fact++;
            powers = 0; 
        } 
    }
    
    let bases = Object.keys(factores);
    let exponentes = Object.values(factores);
    let max = [];
    for(let i = 0; i < bases.length; i++){
        max.push(Math.pow(bases[i], exponentes[i]));
    }
    console.log(Math.max(...max));
    return Math.max(...max);
}

let product = 1;

for(let i = 2; i <= 10; i++){
    product *= getFactores(i);
}
//console.log(product); */

function isPrime(n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    if (n % 3 == 0) return n == 3;

    for (let i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

let num = 1;
let suiche = true;
while(suiche){
    //if(isPrime(num)) continue;
    for(let i = 1; i <= 20; i++){
        if(num % i !== 0){
            num++;
            i = 0;
            continue;
        } 
        if(i === 20){
            console.log(num);
            suiche = false;
        } 
    }
} 

