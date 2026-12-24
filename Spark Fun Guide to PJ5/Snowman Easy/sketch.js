let radio = 100;
let offsetY = 0;
function setup() {
  createCanvas(800, 550);
  background(0, 200, 252);
}

function draw() 
{
  noStroke();
  for(let i = 0; i < 2; i++)
    {
      fill(255);
       ellipse(width / 2, height / 3 + offsetY, radio, radio);
      offsetY += radio * 1.1;
      radio += 50;
      if (offsetY == 300) offsetY = 0;
      if (radio == 250) radio = 100;
    }
  //boca y botones
  
  fill(0);
  circle(width / 2 - 20, height / 3 - 10, 10);
  circle(width / 2 + 10, height / 3 - 5, 10);
  circle(width / 2, height / 2, 10);
  circle(width / 2, height / 2 + 40, 10);
  circle(width / 2, height / 2 + 80, 10);
  //nariz
  fill(255, 165, 0)
  triangle(width / 2 - 20,height / 3 + 15, width / 2 - 60, height / 3 + 5, width / 2 - 20, height / 3 + 5)
  //brazos
  stroke(0)
  strokeWeight(5);
  line(width / 2 - 74, height / 2, width / 2 - 150, 200);
  line(width / 2 - 125, height / 2 - 50, width / 2 - 120, 190);
  line(width / 2 + 74, height / 2, width / 2 + 150, 200);
  line(width / 2 + 125, height / 2 - 50, width / 2 + 120, 190);
  /*
  strokeWeight(5);
  strokeCap(SQUARE);
  line(200, 25, 200, 200);
  quad(25,25, 50,25, 50,100, 25,100);
  triangle(250,100, 300,10, 350,100); */
}