#include <iostream>


long sumaCuadrados(int limite)
{
    long suma = 0;
    for(int i = 1; i < limite + 1; i++)
    {
        suma += i * i;
    }
    return suma;
}

int sumaSecuencia(int limite)
{
    int suma = 0;
    for(int i = 1; i < limite + 1; i++)
    {
        suma += i;
    }
    return suma;
}

int main()
{
    int sumaHasta100 = sumaSecuencia(100);
    long sumaCuadHasta100 = sumaCuadrados(100);
    //std::cout << sumaCuadHasta100 << '\n';
    //std::cout << sumaHasta100 * sumaHasta100 << '\n';
    std::cout << (sumaHasta100 * sumaHasta100) - sumaCuadHasta100 << '\n';
    return 0;
}
