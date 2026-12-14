/* Cuerpos que se ven atraidos por el mouse. Se usa la claase body.js */

let bodies = [];
let mouseAttractor;
//let bodyC;  

function setup() {
  createCanvas(800, 600);
  for(let i = 0; i < 3; i++){
    bodies.push(new Body(8, random(100, width - 100), random(100, height - 100),
     [random(1, 255), random(1, 255), random(1, 255)]));
  }  
  mouseAttractor = new Body(20, mouseX, mouseY, [51, 51, 51]);
}

function draw() {
  background(51);

  mouseAttractor.setPosition(mouseX, mouseY);
  mouseAttractor.show();
  for(let body of bodies){
    mouseAttractor.attract(body);
    body.update();
    body.show();
  }  
  
}
