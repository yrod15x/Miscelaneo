let planets = [];
let star;

function setup() {
  createCanvas(800, 600);
  for(let i = 0; i < 5; i++){
    planets[i] = new Mover(random(1, 5), random(10, width- 50), random(10, height - 50));
  }
  let position = createVector(width / 2, height / 2);
  star = new Attractor(100, position, 0.02);
  let gravForce = createVector(0, 0);
}

function draw() {
  background(51);
  star.show();
  for(let planet of planets){
    gravForce = star.attract(planet);
    planet.applyForce(gravForce);
    planet.update();    
    planet.show();
  }
  
}
