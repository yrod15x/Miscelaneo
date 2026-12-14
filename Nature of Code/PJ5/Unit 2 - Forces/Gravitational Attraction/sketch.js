let planet;
let star;

function setup() {
  createCanvas(800, 600);
  planet = new Mover(3, 300, 150);
  let position = createVector(width / 2, height / 2);
  star = new Attractor(100, position, 0.02);
}

function draw() {
  background(51);

  let gravForce = star.attract(planet);
  planet.applyForce(gravForce);
  planet.update();
  star.show();
  planet.show();
}
