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
  agua = new Liquid(0, height - height / 3, width, height, 1.2)
  pez = new SerVivo(mundoPezW, mundoPezH, 20, [255, 165, 0]);
}

function draw() {
  background(51);
  if(agua.contains(pez)){
    //pescado
    pez.moverse();
    pez.mostrar();
  } 
  //El agua
  agua.show()
  
}
