#include <fstream>
#include <bitset>
using namespace std;
const int MAX_NR = 5e7;
int nr_primes;
// is_prime[x] = 0, if x is prime,
// otherwise is_prime[x] = 1.
bitset<MAX_NR + 1> is_prime;


void eratosthenes(const int &n)
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= n; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= n; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= n; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    int i = (n / 2 + 1) % 2 ? n / 2 + 1 : n / 2 + 2;
    for (; i <= n; i += 2)
    {
        if (is_prime[i] == 0)
        {
            ++nr_primes;
        }
    }
}


int main()
{
    ifstream fin("primcolor.in");

    int n;
    fin >> n;

    eratosthenes(n);

    ofstream fout("primcolor.out");

    // + 2 signifies -> 1 + the composite numbers (in the range [1, n]).
    // If n = 1, then nr_primes = 0, but we still add 2 to it, which is wrong,
    // since we have no "composite numbers" as we consider them in this problem,
    // so we just add 1 signifying the 1 itself, thus we have to consider this
    // very case separately.
    fout << nr_primes + 2 - (n == 1);
}


// Note: for the purposes of this problem, I will consider a number prime if it
// is normally prime and also strictly higher than floor(n / 2).


// ID: #2336.
