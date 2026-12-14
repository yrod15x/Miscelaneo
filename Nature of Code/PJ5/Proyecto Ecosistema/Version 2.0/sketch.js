/* Aplicación que simula un ecosistema acuático y aereo donde hay peces en 
el agua y un ave que vuela y busca zambullirse para alimentarse.*/

let pez;
let mundoPezW;
let mundoPezH;
let agua;   

function setup() {
  createCanvas(1200, 700);
  mundoPezW = createVector(0, width);
  mundoPezH = createVector(height - height / 3, height);
  agua = new Liquid(0, height - height / 3, width, height, 0.02)
  pez = new SerVivo(20, mundoPezW, mundoPezH, [255, 165, 0]);
}

function draw() {
  background(51);
  if(agua.contains(pez)){
    let fuerza = agua.calculateDrag(pez);
    pez.aplicarFuerza(fuerza);    
  } 
  //El agua
  agua.show()
  //Pez
  pez.moverse();
  pez.mostrar();
  
}
