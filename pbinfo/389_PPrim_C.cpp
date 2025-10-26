#include <fstream>
#include <bitset>
using namespace std;
const int MAX_INTERVAL = 33e3;
bitset<MAX_INTERVAL + 1> is_prime;
int nr_P_primes[MAX_INTERVAL + 1];


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= MAX_INTERVAL; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_INTERVAL; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_INTERVAL; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }
}


int gcd(int a, int b)
{
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


void precalc_P_primes(const short &P)
{
    auto is_P_prime = [](int nr, const short &P)
    {
        short P_nr = 1;  // 1 comes from 1 * 'nr'.

        for (int fac = 2; fac * fac <= nr; ++fac)
        {
            // The short-circuits work, it seems.
            if (nr % fac == 0 && fac != nr / fac && gcd(fac, nr / fac) == 1 && ++P_nr > P)
            {
                return false;
            }
        }

        return P_nr == P;
    };

    if (P == 1)
    {
        for (int b = 1; b <= MAX_INTERVAL; ++b)
        {
            nr_P_primes[b] = nr_P_primes[b - 1] + 1;
        }
    }
    else
    {
        // 6 is the first number which isn't a 1-prime (1-p-prime).
        for (int b = 6; b <= MAX_INTERVAL; ++b)
        {
            if (is_prime[b] == 0)
            {
                nr_P_primes[b] = nr_P_primes[b - 1];
            }
            else if (is_P_prime(b, P))
            {
                nr_P_primes[b] = nr_P_primes[b - 1] + 1;
            }
            else
            {
                nr_P_primes[b] = nr_P_primes[b - 1];
            }
        }
    }
}


int main()
{
    eratosthenes();
    ifstream fin("pprim.in");

    short N, P;
    fin >> N >> P;
    precalc_P_primes(P);

    pair<int, int> res_max_interval;
    int max_nr_p_primes = 0;
    while (N--)
    {
        int a, b;
        fin >> a >> b;
        if (a > b)
        {
            swap(a, b);
        }

        if (nr_P_primes[b] - nr_P_primes[a - 1] >= max_nr_p_primes)
        {
            max_nr_p_primes = nr_P_primes[b] - nr_P_primes[a - 1];
            res_max_interval = {a, b};
        }
    }

    ofstream fout("pprim.out");
    
    if (res_max_interval.first)
    {
        fout << res_max_interval.first << " " << res_max_interval.second;
    }
    else
    {
        fout << "nu exista";
    }
}


// ID: #1823.