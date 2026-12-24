let tamano;
function setup() {
  createCanvas(400, 400);
  tamano = width / 16;
}

function draw() {
  background(0);
  
  let posX = tamano;
  let posY = 0;
  let fila = 1;
  fill(255, 61, 148, 150);
  //Cacho Izquierdo
  for(let i = 1; i <= 3; i++)
    {
      posY = tamano * i + 1;
      ponerPiezas(posX, posY, i);
      fila++;
    }
  //Puente cacho cara izquierda
  posX = tamano * fila;
  posY += tamano;
  fila++;
  ponerPiezas(posX, posY, 1);
  //Cacho Derecho
  posX = width - tamano * 2;
  for(let i = 1; i <= 3; i++)
    {
      posY = tamano * i + 1;
      ponerPiezas(posX, posY, i);
      posX -= tamano;
    }
  //Puente cacho cara derecha
  fila++;
  ponerPiezas(posX, posY + tamano, 1);
  //Lineas de la frente
  posX = tamano * fila;
  posY += tamano;
  ponerPiezas(posX, posY, 4);
  fila--;
  posX = tamano * fila - tamano;
  posY = tamano * fila;
  ponerPiezas(posX, posY, 8);
  //ojos
  posY += tamano;
  for(let i = 0; i < 3; i++)
  {
    if(i == 1)
    {
      ponerPiezas(posX, posY, 2);
      posX += tamano * 3 + tamano; 
    }
    else
    {
      ponerPiezas(posX, posY, 1);
      posX += tamano * 3; 
    } 
  }
  fila--;
  posY += tamano;
  posX = tamano * fila;
  ponerPiezas(posX, posY, 1);
  posX += tamano * 2;
  ponerPiezas(posX, posY, 4);
  posX += tamano * 5;
  ponerPiezas(posX, posY, 1);
  //mitad cara
  posY += tamano;
  posX = tamano * fila;
  ponerPiezas(posX, posY, 8);
  //Boca
  posY += tamano;
  posX = tamano * fila;
  ponerPiezas(posX, posY, 1);
  posX += tamano * 2
  ponerPiezas(posX, posY, 4);
  posX += tamano * 5
  ponerPiezas(posX, posY, 1);
  //mandibula y cuernos de abajo
  posX = tamano;
  posY += tamano;
  ponerPiezas(posX, posY, 3);
  ponerPiezas(posX * 6, posY, 1);
  ponerPiezas(posX * 9, posY, 1);
  ponerPiezas(posX * 12, posY, 3);
  posX = tamano;
  posY += tamano;
  ponerPiezas(posX, posY, 2);
  ponerPiezas(posX * 13, posY, 2);
  posX = tamano;
  posY += tamano;
  ponerPiezas(posX, posY, 1);
  ponerPiezas(posX * 14, posY, 1);
}

function ponerPiezas(posX, posY, numPiezas, tam = 25)
{
   for(let i = 0; i < numPiezas * tam; i  += tam)
     {
        rect(posX + i, posY, tam, tam);
     }
}