//Programa que verifica que el nombre de una persona este en una lista de nombres para ser
//considerado un amigo

function esAmigo(listaNom, nombre)
{
    //Imprime en consola si una persona esta en una lista de nombres.
    let amigos = [];
    for(let i = 0; i < 4; i++)
    {
        amigos.push(listaNom[Math.floor(Math.random() * listaNom.length) + 1]);
        //console.log(amigos[i]);
    }

    switch(nombre)
    {
        case amigos[0], amigos[1], amigos[2], amigos[3]:
            console.log(`${nombre} es amigo`);
            break;
        default:
            console.log(`${nombre} no es amigo`);
    }
}

let nombres = ['Johnny', 'Lina', 'Jazmin', 'Luis', 'Richard', 'Marion', 'Jesus', 'Camilo'];
let amigo = nombres[Math.floor(Math.random() * nombres.length) + 1];

console.log(`El nombre del amigo a buscar es ${amigo}`);
esAmigo(nombres, amigo);