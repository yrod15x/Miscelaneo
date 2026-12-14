//Simula el disparo de una bala de cañon al hacer click en el mouse

let bala;
let disparo;
function setup() {
  createCanvas(800, 600);
  bala = new Body(20, 30, height - 25, [22, 156, 100]);
  bala.setTrail(false)
  disparo = p5.Vector.fromAngle(180, -150);
  //disparo = createVector(100, -100);
}

function draw() {
  background(51);
  let gravedad = createVector(0, 0.2);
  let tempGravedad = p5.Vector.mult(gravedad, bala.getMass());  
  bala.applyForce(tempGravedad);
  if(bala.contactEdge()){
    bala.bounceEdge();
  } 
  bala.show();
  bala.update();
  bala.checkEdges();
}

function mousePressed(){
  bala.applyForce(disparo);
}
