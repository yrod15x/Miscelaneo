/* Computer will try to guess a number using random numbers and the setInterval function.
The computer will try to guess a number in 5 tries*/

let turns = 0;
let limit = 100;
let minLimit = 1;
let numGuess  = Math.floor(Math.random() * limit) + minLimit;
console.log(numGuess);

let id = setInterval(()=>{
    let num = Math.floor(Math.random() * limit) + minLimit;
    if(num > numGuess){
        console.log(`${num} es mayor.`);
        limit = numGuess;
        minLimit = 1;
    }
    else if(num < numGuess){
        console.log(`${num} es menor.`);
        minLimit = num;
        limit = numGuess;
    }
    //Si se acaban los turnos se cancela llamar el intervalo
    if(turns === 5 || num === numGuess){
        if(num === numGuess) console.log(`Se adivino el numero. Excelente.`);
        if(turns === 5) console.log("Se acabaron las opciones. Se perdio.");
        clearInterval(id);
    }
    turns++;
}, 3000);
