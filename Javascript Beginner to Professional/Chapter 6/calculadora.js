/* Función que crea una simulación de una calcualdora que recibe dos valores y
un signo y devuelve el resultado. */

let calcualdora = function(num1, num2, signo){
    switch(signo){
        case '+':
            return num1 + num2;
        break;
        case '-':
            return num1 - num2;
        break;
        case '*':
            return num1 * num2;
        break;
        case '/':
            if(num2 != 0){
                return num1 / num2;
            }
            else{
                console.log("Division por 0");
                return undefined;
            }
        break;
        default:
            console.log("Operacion no es posible");
            return undefined;    
    }
}

console.log(calcualdora(1, 0, '/'));