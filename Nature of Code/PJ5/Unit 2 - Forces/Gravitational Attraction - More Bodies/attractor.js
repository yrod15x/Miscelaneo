/* Clase que reprsenta un objeto estacionario con masa y posición que actua 
como cuerpo que atrae a otros objetos usando fuerza de atracción gravitatoria*/

class Attractor{
    constructor(mass, position, gravityConst){
        this.position = position;
        this.mass = mass;
        this.radio = Math.sqrt(this.mass) * 10;
        this.gravityConst = gravityConst;
    }
    show(){
        stroke(0);
        fill(175, 200, 80);
        circle(this.position.x, this.position.y, this.radio);
    }
    /* Fg = (ConstGravit * m1 * m2 / dist^2) * vecDist */
    attract(mover){
        //Se crea el vector inicial con la distancia. dist = pos1 - pos2 
        let force = p5.Vector.sub(this.position, mover.getPosition()); 
        //Halla la distancia y se restringe para evitar valores extremos. (5 y 25)
        // La distancia es la maginitud del vector distancia
        let distance = force.mag();
        distance = constrain(distance, 5, 15);
        //Se calcula fuerza de gravitación
        let strength = (this.gravityConst * this.mass * mover.getMass()) / 
                        (distance * distance);
        //la dirección gravitatoria es el VecDist normalizado. Su magnitud es la fuerza.
        //force.normalize();
        //force.mult(strength);
        force.setMag(strength);
        return force;                 
    }
}
