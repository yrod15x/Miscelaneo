"""User enters name and interactively derives anagram phrase from name.
Requires access to an external English word dictionary file
and file-loading module "load_dictionary.py"
"""

""" Counter devuelve la cuenta de repeteciones en un iterable
   >> Counter("yesid")
   -> Counter({'y': 1, 'e': 1, 's': 1, 'i': 1, 'd': 1})
   Si hay el mismo numero de letras en dos palabras son anágramas
"""
import sys
from collections import Counter
from load_dictionary import cargar

palabras_dict: list[str] = cargar("words.txt")

def encontrar_anagramas(nombre: str, lista_palabras: list[str])-> None:
    """Lee un nombre y una lista de palabras(diccionario mundo real)
    y muestra todos los anagramas derivados del nombre"""
    mapa_letra_nombre: Counter[str] = Counter(nombre)
    anagramas: list[str] = []
    #Revisa cada palabra en la lista para ver si es un anagrama del nombre
    for palabra in lista_palabras:
        #acumula las letras que esten en ambos nombre y palabra de lista
        temporal: str = ""
        mapa_letra_palabra = Counter(palabra.lower())
        for letra in palabra:
            #revisa que contador de palabras no sea mayor a las del nombre
            #da palabras de <= tamaño que el nombre: yesid -> yes
            if mapa_letra_palabra[letra] <= mapa_letra_nombre[letra]:
                temporal += letra
        #si sus contadores son iguales hay anágrama        
        if Counter(temporal) == mapa_letra_palabra:
            anagramas.append(palabra)
    print(*anagramas, sep='\n')
    print()
    print(f"Letras faltantes {nombre}")
    print(f"Cantidad de letras faltantes: {len(nombre)}")
    print(f"Cantidad de anagramas faltantes: {len(anagramas)}")

def procesar_opciones(nombre: str) -> str:
    """Compara nombre ingresado por el usuario con las letras
    faltantes del nombre inicial y devuelve opciones acceptables"""
    #candidata: str = ""
    while True:
        opcion: str = input("\nEscoja una opcion o ENTER para empezar de nuevo"
                            "o # para terminar >> ")
        if opcion == "":
            main()
        elif opcion == "#":
            sys.exit()
        else:
            candidata = "".join(opcion.lower().split())
        letras_faltantes_list = list(nombre)
        #Sacar las letras que ya se usaron
        for letra in candidata:
            if letra in letras_faltantes_list:
                letras_faltantes_list.remove(letra)
        #Revisa letras que no se han usado pero que son válidas        
        if len(nombre) - len(letras_faltantes_list) == len(candidata):
            break
        else:
            print("Opcion invalida! Digite otra opcion!", file=sys.stderr)
    nombre = "".join(letras_faltantes_list)
    return opcion, nombre                        

def main():
    """Agruap las dos funciones anteriores y determinando si el usuario 
    ha hecho una frase anagrámica correcta a partir de su nombre"""
    nombre_inicial: str = input("Ingrese un nombre >> ")
    nombre: str = "".join(nombre_inicial.lower().split())
    nombre = nombre.replace("-", "")
    limite = len(nombre)
    frase: str = ""
    corriendo: bool = True

    while corriendo:
        frase_temp = frase.replace(" ", "")
        if len(frase_temp) < limite:
            print(f"Tamano de la frase anagramica = {len(frase_temp)}")
            #encontrar los anágramas
            encontrar_anagramas(nombre, palabras_dict)
            print(f"Frase anagramica actual >> {frase}")
            #Procesar opciones del usuario
            opcion, nombre = procesar_opciones(nombre)
            frase += opcion + " "
        #Si ya se usuaron todas las letras    
        elif len(frase_temp) == limite:
            print("\n*****PROCESO TERMINADO*****")
            print(f"Anagrama del nombre >> {frase}")
            print()
            intentar_denuevo: str = input("\n\nENTER para otro nombre, "
            "n para terminar\n")
            if intentar_denuevo.lower() == "n":
                corriendo = False
                sys.exit()
            else:
                main()    

if __name__ == "__main__":
    main()
