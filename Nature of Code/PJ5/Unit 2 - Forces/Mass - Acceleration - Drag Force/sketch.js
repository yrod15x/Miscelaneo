let movers = [];
let liquid;

function setup() {
  createCanvas(800, 600);
  for(let i = 0; i < 8; i++)
  {
    movers[i] = new Mover(random(5, 12), 60 + i * 100, 50);
  }
  
  liquid = new Liquid(0, height / 2, width, height / 2, random(0, 100));
}

function draw() {
  background(213, 255, 255, 100);
  liquid.show();
  for(let mover of movers)
  {
    if(liquid.contains(mover)){
      let dragForce = liquid.calculateDrag(mover);
      mover.applyForce(dragForce);
    }
    let gravity = createVector(0, 0.1 * mover.getMass());
    mover.applyForce(gravity);
    mover.update();
    mover.show();
    mover.checkEdges();
  }
  
}
