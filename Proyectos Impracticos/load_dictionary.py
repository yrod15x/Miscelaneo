"""Load a text file as a list.
Arguments: -text file name
Exceptions: -IOError if filename not found.
Returns:
-A list of all words in text file in lower case.
Requires-import sys
"""

import sys

def cargar(archivo:str)->list:
    """Abre un archivo y devuelve una lista de palbras en minusculas"""
    try:
        with open(archivo) as in_file:
            palabras = in_file.read().strip().split('\n')
            palabras = [p.lower() for p in palabras]
            return palabras
    except IOError as e:
        print(f"{e}\n Abriendo {archivo}. Cerrando el programa.")
        sys.exit(1)