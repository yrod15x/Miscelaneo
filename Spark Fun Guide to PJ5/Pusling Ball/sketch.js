/* Objeto que se mueve horizontalmente, creciendo y decreciendo su tamaño
a medida que sigue su recorrido. Rebota en los bordes*/

let x = 400;
let xSpeed = 3;
let ballSize;
let crecio = false;

function setup() {
  createCanvas(800, 600);
  smooth();
  ballSize = 1;
}

function draw() {
  background(51);
  fill(0, 255, 0);
  circle(x, 300, ballSize, ballSize);
  x += xSpeed;
  if(x >= width - (ballSize / 2) || x < ballSize / 2){
    xSpeed *= -1;
  }
  if(crecio === false){
    ballSize += 0.5;
    if(ballSize >= 100){
      crecio = true;
    } 
  }
  else{
    ballSize -= 0.5;
    if(ballSize <= 1){
      crecio = false;
    }
  }
  
  
}
