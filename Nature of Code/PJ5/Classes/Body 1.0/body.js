class Body{
    constructor(mass, posX, posY, color){
        this.color = color;
        this.mass = mass;
        this.radioScale = 5;
        // La masa influye en el tamaño del objeto. Se usa la raíz cuadrada para
        // moderar el crecimiento y radioScale para variar su tamaño.
        this.radio = Math.sqrt(this.mass) * this.radioScale;
        this.position = createVector(posX , posY);
        this.velocity = createVector(0 ,0);
        this.acceleration = createVector(0, 0);
        this.trail = [];
        this.gravityConst = random(0, 1);        
    }
    show(){
        let rad = this.radio ;
        if(this.trail.length > 120) this.trail.splice(0, 1);
        noStroke();
        for(let pos of this.trail){            
            if(Math.round(rad) === Math.round(this.radio * 2)) rad = this.radio;
            rad += this.radio / this.trail.length;
            fill(this.color[0], this.color[1], this.color[2], 10);
            circle(pos.x, pos.y, rad);
        }
        //stroke(0);
        fill(this.color[0], this.color[1], this.color[2]);
        circle(this.position.x, this.position.y, this.radio * 2);
        
    }
    applyForce(force){
        /* Aplica la segunda ley de Newton: A = F / M.
          Se crea un vector temporal para dividir la fuerza por la masa sin
          modificar el vector force original. */
        let tempForce = p5.Vector.div(force, this.mass);
        this.acceleration.add(tempForce); 
    }
    update(){
        //La aceleración modifica la velocidad
        this.velocity.add(this.acceleration);
        //La velocidad modifica la posición
        this.position.add(this.velocity);        /
        // Reinicia la aceleración para evitar que se acumule entre actualizaciones.
        this.acceleration.mult(0);
        let pos = createVector(this.position.x, this.position.y);
        this.trail.push(pos);  
    }
    checkEdges(){
        //Rebotar en los bordes, como son vectores se debe actualizar posición y velocidad 
        if(this.position.x > width - this.radio){
            this.position.x = width - this.radio;
            this.velocity.x *= -1;
        }else if(this.position.x < this.radio){
            this.position.x = this.radio;
            this.velocity.x *= -1;
        }
        if(this.position.y > height - this.radio){
            this.position.y = height - this.radio;
            this.velocity.y *= -1;
        }
    }
    contactEdge(){
        //Revisa si el objeto toca el borde inferior a 1 pixel de distancia
        return (this.position.y > height - this.radio - 1);
    }
    bounceEdges(){
        // Reduce la velocidad vertical cuando el objeto rebota en el borde inferior.
        let bounce = -0.9; // Invierte la dirección y conserva el 90 % de la velocidad.
        if(this.position.y > height - this.radio){
            this.position.y = height - this.radio;
            //Pierde velocidad por cierta taza
            this.velocity.y *= bounce;
        }
    }
    /* Fg = (ConstGravit * m1 * m2 / dist^2) * vecDist */
    attract(body){
        //Se crea el vector inicial con la distancia. dist = pos1 - pos2 
        let force = p5.Vector.sub(this.position, body.getPosition()); 
        //Halla la distancia y se restringe para evitar valores extremos. (5 y 25)
        // La distancia es la maginitud del vector distancia
        let distance = force.mag();
        distance = constrain(distance, 5, 15);
        //Se calcula fuerza de gravitación
        let strength = (this.gravityConst * this.mass * this.mass) / 
                        (distance * distance);
        //la dirección gravitatoria es el VecDist normalizado. Su magnitud es la fuerza.
        //force.normalize();
        //force.mult(strength);
        force.setMag(strength);
        body.applyForce(force);                 
    }
    getPosition(){
        return this.position;
    }
    setPosition(posX, posY){
        this.position.x = posX;
        this.position.y = posY;
    }
    getVelocity(){
        return this.velocity; 
    }
    getRadio(){
        return this.radio;
    }
    getMass(){
        return this.mass;
    }
    getRadioScale(){
        return this.radioScale;
    }
}
