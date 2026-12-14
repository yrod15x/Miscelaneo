/* Hallar la suma de los multiplos de 5 y 3 por debajo de 1000*/

function esMultiplo3o5(num){
    return (num % 3 == 0 || num % 5 == 0)
}

let suma = 0;

for(let i = 1; i < 1000; i++){
    if(esMultiplo3o5(i)){
        suma += i;
    }  
}

console.log(suma)