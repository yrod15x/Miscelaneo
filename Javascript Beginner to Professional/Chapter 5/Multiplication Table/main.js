/* Muestra una tabla de multiplicación */

let tabla = [];
const numLimite = 10;

for(let i = 0; i <= numLimite; i++){
    let filas = [];
    for(let j = 0; j <= numLimite; j++){
        filas.push(i * j);
    }
    tabla.push(filas);
}

let cols = [];
for(let i = 1; i <= numLimite; i++){
    cols.push(i);
}

console.table(tabla, cols);

