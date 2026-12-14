min_lim = 100 * 100
max_lim = 999 * 999

possible_pal = []
for n in range(min_lim, max_lim):
    pos = str(n)
    if str(pos[0]) == str(pos[-1]):
        if pos == pos[::-1]:
            possible_pal.append(n)

def es_divisible(numeros: list[int])->list[int]:
    pal_validos: list[int] = []    
    for num in numeros:
        for i in range(100, 1000):
            if num % i == 0:
                #print(f"{num} / {i} = {num//i}")
                for j in range(i, 1000):
                    if i * j == num and num not in pal_validos:
                        pal_validos.append(num)
                        #print(f"{i} * {j} = {i * j}")
                        break                         
    return pal_validos            

palin_validos: list[int] = es_divisible(possible_pal)             
print(f"El mayor numero palindromo de 3 cifras es {palin_validos[-1]}")