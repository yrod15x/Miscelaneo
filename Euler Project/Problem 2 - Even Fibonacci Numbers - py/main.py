"""Halla la suma de los números de Fibonacci pares menores a 4 millones"""

def fibonacci():
    """Halla la suma de los números de Fibonacci pares menores a 4 millones"""
    anterior,actual = 0, 1
    fibo: list[int] = []
    suma: int = 0
    while True:
        suma = anterior + actual
        if suma < 4000000:
            if suma % 2 == 0:
                fibo.append(suma)
            anterior, actual = actual, suma
        else:
            break     
    return fibo      

print(sum(fibonacci()))           