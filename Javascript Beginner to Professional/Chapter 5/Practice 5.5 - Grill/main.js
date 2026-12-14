/* Muestra una grilla de 8 x 8 en pantalla, usando arreglos */

let grid = [];
const numCells = 64;
let cont = 0;
let row = [];

for(let i = 0; i < numCells + 1; i++){
    if(cont % 8 === 0){
        if(row.length == 8){
            grid.push(row);
        }
        row = [];  
    }
    cont++;
    row.push(cont);
}

console.table(grid);
