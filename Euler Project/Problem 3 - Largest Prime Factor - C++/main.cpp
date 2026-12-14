#include <iostream>
#include <vector>
#include <cmath>

/* Cuál es el factor primo más grande que 600851475143.
No se trata de bucar primos sino de factorizar cifras grandes
Un número no tiene más factores que la cantidad que representa su
raíz cuadrada*/

long long raiz(long long num)
{
    return static_cast<long long>
    (sqrt(static_cast<long double>(num)));
}

std::vector<long long> getPrimos(long long limite)
{
    std::vector<long long> primos;
    std::vector<bool> sonPrimos(limite + 1, true);
    sonPrimos[0] = sonPrimos[1] = false;

    for(long long i = 2; i * i < limite; i++)
    {
        if(sonPrimos[i])
        {
            for(long long j = i; j * i <= limite; j++)
            {
                sonPrimos[i*j] = false;
            }
        }
    }



    for(auto i = 2; i < sonPrimos.size(); i++)
    {
        if(sonPrimos[i]) primos.push_back(i);
    }

    return primos;
}

bool isPrime(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    if (n % 3 == 0) return n == 3;

    for (long long i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }

    return true;
}

void factorizar(long long num)
{
    long long facts = static_cast<int>(std::sqrt(num));
    std::vector<long long> factores = getPrimos(facts);
    int cont = 0;
    while(num >= 1 && cont < factores.size())
    {
        //std::cout << num << " % " << factores[cont] << " === ";
        if(isPrime(num))
        {
            std::cout << num << " ";
            break;
        }
        if(num % factores[cont] == 0)
        {
            std::cout << factores[cont] << " ";
            num = static_cast<int>(num / factores[cont]);
        }
        else
        {
            cont++;
        }
        //if(num == 1) std::cout << num << " ";

    }
    std::vector<int> validFactores;

}


void factorizar2(long long num) {
    if (num < 2) {
        std::cout << "No tiene factores primos.\n";
        return;
    }

    for (long long d = 2; d <= num / d; ++d) {
        while (num % d == 0)
        {
            if(isPrime(d)) std::cout << "->" << d << '\n';
            //std::cout << d << ' ';
            num /= d;
        }
    }

    // Si queda un número mayor que 1, también es primo.
    if (num > 1)
    {
        if(isPrime(num)) std::cout << "->" << num << '\n';
        //std::cout << num ;
    }

    std::cout << '\n';
}

int main()
{
    factorizar2(600851475143);
    //std::vector<int> primos = getPrimos(raiz(600851475143));
    return 0;
}
