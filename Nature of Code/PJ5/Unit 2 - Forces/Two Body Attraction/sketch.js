/* Dos cuerpos que se atraen mutuamente, usan la clase Body */

let bodyA;
let bodyB;
//let bodyC;  

function setup() {
  createCanvas(800, 600);
  bodyA = new Body(10, 400, 200);
  bodyB = new Body(5, 400, 400);
  //bodyC = new Body(7, 200, 300);
  //bodyA.velocity = createVector(1, 0);
  //bodyB.velocity = createVector(-1, 0);
  //bodyC.velocity = createVector(-1, 0);
}

function draw() {
  background(51);

  bodyA.attract(bodyB);
  bodyB.attract(bodyA);
  //bodyA.attract(bodyC);
  //bodyB.attract(bodyC);
  //bodyC.attract(bodyA);
  //bodyC.attract(bodyB);
  bodyA.update();
  bodyA.show();
  bodyB.update();
  bodyB.show();
  //bodyC.update();
  //bodyC.show();
}
