
const maxTurns = 5;
const limit = 20;
const solution = Math.floor(Math.random() * limit) + 1;
let turns = 0;
let userGuess = 0;

while(turns <= maxTurns){
    userGuess = Number(prompt(`Ingrese un numero de 1 a ${limit}`));
    if(userGuess === solution){
        alert(`Usted ha advinado el numero ${solution} en ${turns} turnos`);
        break;
    }
    else if(userGuess < solution){
        alert("Su numero es menor al buscado");
    }
    else if(userGuess > solution){
        alert("Su numero es mayor al buscado");
    }
    turns++;
    if(turns === maxTurns){
        alert("Usted agoto los turnos");
        break;
    }
}