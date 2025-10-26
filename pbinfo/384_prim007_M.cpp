#include <iostream>
#include <bitset>
using namespace std;
using LL = long long;
const short MAX_NR = 1e4 - 1;
// Yes, the result can easily surpass 2^32 - 1, e.g.
// if we have 10^5 1's, which, with the handshake formula
// results in the number of pairs whose sum is prime of 4.999.950.000.
LL occ[MAX_NR + 1];
bitset<2 * MAX_NR + 1> is_prime;


void Eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;
    const short &aux = 2 * MAX_NR;
    
    for (short j = 4; j <= aux; j += 2)
    {
        is_prime[j] = 1;
    }
    
    for (short i = 3; i * i <= aux; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (short j = i * i; j <= aux; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    
    while (n--)
    {
        short nr;
        cin >> nr;

        ++occ[nr];
    }

    // Faster to precompute it... (maximum distinct nrs is 10^4, checking if a nr.
    // is prime (with my algorithm) is O(sqrt(nr)) at worst, so it's going to be
    // O(10^4 * sqrt(10^4)) = 10^6; doing the sieve for nrs <= 2 * 9.999 is going to be
    // O(2 * 9.999 * log2(log2(2 * 9.999))) ~= 76.726, so yeah...... always check this
    // kind of thing...)
    Eratosthenes();

    LL res = 0;
    for (short i = 1; i <= MAX_NR; i += 2)
    {
        for (short j = 0; j <= MAX_NR; j += 2)
        {
            if (is_prime[i + j] == 0)
            {
                res += occ[i] * occ[j];
            }
        }
    }

    // The manual calculations (kind of like edge cases).
    res += (occ[1] * (occ[1] - 1)) / 2;
    res += occ[0] * occ[2];

    cout << res;
}


// Note: the problems were:
// you could also get 0 as a number, which leads to another problem,
// namely that you also have to count the sum of the products between
// the number of occurrences of 0 and number of occurrences of every
// prime number given in the sequence (since you count the numbers in
// odd-even pairs, the pair 0 2 will be missed, so you have to count that
// manually); and last, you also had to count the number
// of 1's using the handshake formula with the number of occurrences of 1;
// not hard to see you have to use the handshake formula and not multiply the
// number of occurrences of 1 by anything else; it is the only number whose
// double (i.e. addition with itself) gives a prime number (again, not hard
// to see).

// Note2: It's faster to go through every possible odd-even pair than
// keeping the actual given elements in an array and traversing that array
// in O(N^2) and calculating the pairs that way; it kind of makes sense though,
// since for the array approach you have (max.) (10^4)^2 calculations (array element
// accessing, if's, adding, subtracting etc.), while for the odd-even pairs approach
// you have (10^4 / 2)^2 = 25 * 10^6 calculations (4 times less than the array approach).


// ID: #2329.