/* Clase que representa una fluido dentro del canvas con su coeficiente de densidad */
class Liquid{
    constructor(posX, posY, wdth, hght, dragCoef){
        this.posX = posX;
        this.posY = posY;
        this.wdth = wdth;
        this.hght = hght;
        this.dragCoef = dragCoef;
    }
    show(){
        noStroke();
        fill(64, 164, 223, 100);
        rect(this.posX, this.posY, this.wdth, this.hght);
    }
    contains(mover){
        //Determina si un objeto esta dentro de los límites del fluido
        let movPos = mover.getPosicion();
        return ((movPos.x > this.posX && movPos.x <= this.posX + this.wdth) &&
                 (movPos.y > this.posY && movPos.y <= this.posY + this.hght))   
    }
    calculateDrag(mover){
        /*dragForce = rapidez^2 * coefDrag * areaFrontal *velocidad(normalizada).
         La formula se parte en dos
        (rapidez^2 * coefDrag) * (velocidad(normalizada) * -1)  
        rapidez es la magnitud de la velocidad */

        let speed = mover.getVelocidad().mag();
        let dragMagnitude = this.dragCoef * speed * speed * (Math.sqrt(mover.getTamano())/ mover.getTamanoEscala());
        //Para normalizar y no cambiar la velocidad original
        let dragForce = mover.getVelocidad().copy();
        dragForce.mult(-1);
        dragForce.setMag(dragMagnitude);
        /*Limito el vector de la fuerza de arrastre para que el objeto no rebote en 
        la superfice a mayor coeficiente de arrastre del líquido */
        dragForce.limit(10);
        return dragForce;
    }
}
