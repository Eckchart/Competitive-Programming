#include <fstream>
#include <iostream>
#include <bitset>
#include <unordered_set>
#include <vector>
using namespace std;
const int SQRT_MAX_NR = 1e5;
bitset<SQRT_MAX_NR + 1> is_prime;
unordered_set<int> primes;
vector<int> non_primes;
int nr_sec_task;


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= SQRT_MAX_NR; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= SQRT_MAX_NR; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= SQRT_MAX_NR; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }
}


/**
 * @brief: Returns false if @param nr has a prime given in the list in its prime
 * factorisation; else, it returns true.
 */
bool prime_factorisation(int &nr)
{
    if (nr % 2 == 0)
    {
        if (primes.find(2) != end(primes))
        {
            return false;
        }
        while (nr % 2 == 0)
        {
            nr /= 2;
        }
    }

    for (int prime_fac = 3; prime_fac * prime_fac <= nr; prime_fac += 2)
    {
        if (nr % prime_fac == 0)
        {
            if (primes.find(prime_fac) != end(primes))
            {
                return false;
            }
            while (nr % prime_fac == 0)
            {
                nr /= prime_fac;
            }
        }
    }

    if (nr > 1 && primes.find(nr) != end(primes))
    {
        return false;
    }
    return true;
}


int main()
{
    eratosthenes();
    ifstream fin("compuneri.in");

    int N;
    fin >> N;

    int nr_primes = 0;
    while (N--)
    {
        int nr;
        fin >> nr;

        if (is_prime[nr] == 0)
        {
            ++nr_primes;
            primes.emplace(nr);
        }
        else
        {
            non_primes.emplace_back(nr);
        }
    }
    
    for (int &non_prime : non_primes)
    {
        nr_sec_task += prime_factorisation(non_prime);
    }

    ofstream fout("compuneri.out");

    fout << nr_primes << " " << nr_sec_task;
}


// ID: #141.