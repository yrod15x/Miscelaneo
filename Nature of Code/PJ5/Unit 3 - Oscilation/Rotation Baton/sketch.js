/* Programa que simula la rotación de un objeto tipo batón (dos pelotas conectadas 
a una línea) para praticar rotate() y translate(). 
  1. Se debe usar translate() porque el objeto va a rotar de acuerdo a su punto
    de orígen.
  2. Se rota de acuerdo a un ángulo. En PJ5 esta en radianes por defecto 
 */

let angulo = 0;

function setup() {
  createCanvas(800, 600);
}

function draw() {
  background(51);
  translate(width / 2, height / 2);
  //Para que convierta el ángulo en radianes = angleMode(DEGREES) en setUp
   rotate(TWO_PI * angulo / 360) ;
  fill(255, 255, 0);
  //Para que rote desde el centro 
  rectMode(CENTER);
  rect(0, 0, 300, 10);
  circle(-150, 0, 50);
  circle(150, 0, 50);
  angulo += 1;
}
