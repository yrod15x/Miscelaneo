let position;
let points;
let speed; 

function setup() {
  createCanvas(400, 400);
  position = createVector(20, height / 2 );
  points = [];
  speed = 1; 
}

function draw() {
  background(52);
  noStroke();
  fill(234, 20, 5);
  circle(position.x, position.y, 40);
  //Se dbe crear esta variable para guardar las posiciones viejas 
  let pos = createVector(position.x, position.y);
  points.push(pos);
  if(points.length > 150){
    points.splice(0, 1);
  }
  position.x += speed;
  trail(points);
  if(position.x >= width - 20 || position.x <= 20){
    speed *= -1;
  }   
}

function trail(puntos){
  fill(134, 0, 5, 10);
  let rad = 0;
  for(let pos of puntos){    
    circle(pos.x, pos.y, rad);
    if(rad === 40) rad = 0;
    rad += 0.3;    
  }
}
