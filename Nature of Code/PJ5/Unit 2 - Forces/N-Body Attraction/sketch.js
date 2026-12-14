/* Dos cuerpos que se atraen mutuamente, usan la clase Body */

let bodies = []; 
//let bodyC;  

function setup() {
  createCanvas(800, 600);
  for(let i = 0; i < 10; i++){
    bodies.push(new Body(5, random(200, width - 200), random(100, height - 100)))
  }
    //bodyC = new Body(7, 200, 300);
  //bodyA.velocity = createVector(1, 0);
  //bodyB.velocity = createVector(-1, 0);
  //bodyC.velocity = createVector(-1, 0);
}

function draw() {
  background(51);

  for(let i = 0; i < 10; i++){
    for(let j = 0; j < 10; j++){
      if(i != j){
        bodies[j].attract(bodies[i]);
      }
    }
    bodies[i].update();
    bodies[i].show();
  }

  
}
