/* Simular un auto que se mueva por pantalla al oprimir las teclas 
direccionales y cambie de dirección al hacer este moviemiento.*/

let velocidad;
let posicion;
let angulo;
let direccion;
let farola1;
let farola2;

function setup() {
  createCanvas(800, 600);
  velocidad = createVector(0, 0);
  posicion = createVector(20, height / 2);
  //Muy importante inicializarlo aqui, no permite rotarlo
  angulo = 0;
  direccion = 'der';
  farola1 = 30;
  farola2 = 30;
  rectMode(CENTER);
}

function draw() {
  background(51);
  fill(0, 240, 20);
  push();
  translate(posicion.x, posicion.y);
  rotate(angulo);
  rect(0, 0, 60, 30);  
  circle(farola1, -8, 10);
  circle(farola2, 8, 10);
  pop();
}

function keyPressed(){
  /* Para orientarla correctamente, el ángulo debe corresponder al sentido actual: 0
   para la derecha y PI para la izquierda.*/
  if(key === 'ArrowRight'){
    if(direccion === 'izq'){
      angulo = 0;      
    }
    direccion = 'der'; 
    velocidad.x += 2;
    posicion.x += velocidad.x;   
  }
  if(key === 'ArrowLeft'){
    if(direccion === 'der'){
      angulo = PI;      
    }
    direccion = 'izq'; 
    velocidad.x -= 2;
    posicion.x -= velocidad.x;
    
  }
  //console.log(angulo); 
}