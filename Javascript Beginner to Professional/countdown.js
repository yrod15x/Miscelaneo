//Crea una conteo regresivo usando funciones anidadas

let start = 10;

function countDown(valueCont)
{
    console.log(valueCont);
    if(valueCont < 1)
    {
        return valueCont;
    }
    else
    {
        return countDown(valueCont - 1);
    }

}

countDown(start);