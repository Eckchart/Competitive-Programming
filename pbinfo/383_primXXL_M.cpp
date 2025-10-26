#include <fstream>
#include <cmath>
#include <bitset>
#include <vector>
using namespace std;
const int MAX_SIZE = 1e6, MAX_NR_SIZE = 1e9;
int k;
vector<int> primes = {2};
vector<int> exps_factorial;  
bitset<MAX_SIZE> is_prime;


void precalc_primes()
{
    for (int j = 4; j <= k; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= k; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= k; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    for (int cand_prime = 3; cand_prime <= k; cand_prime += 2)
    {
        if (is_prime[cand_prime] == 0)
        {
            primes.emplace_back(cand_prime);
        }
    }
}


void get_exps()
{
    const double aux = log(MAX_NR_SIZE);
    
    for (const int &prime : primes)
    {
        int cur_pow = prime;
        while (cur_pow <= k)
        {
            exps_factorial[prime] += k / cur_pow;
            // Equivalent to: prime^exps_factorial[prime] > MAX_NR_SIZE (mathematically, at least).
            if (exps_factorial[prime] > aux / log(prime))
            {
                break;
            }
            cur_pow *= prime;
        }
    }
}


bool is_div(int &nr)
{
    int cur_exp = 0;
    for (const int &prime : primes)
    {
        if (prime * prime > nr)
        {
            break;
        }
        
        while (nr % prime == 0)
        {
            nr /= prime;
            ++cur_exp;
        }
        if (cur_exp > exps_factorial[prime])
        {
            return false;
        }
        cur_exp = 0;
    }
    
    if (nr > k)
    {
        return false;
    }
    
    return true;
}


int main()
{
    ifstream fin("primxxl.in");

    short n;
    fin >> n >> k;
    // 'k + 1' and not 'k' since 'k' itself may be prime!
    exps_factorial.resize(k + 1);
    
    precalc_primes();
    get_exps();

    short res = 0;
    while (n--)
    {
        int nr;
        fin >> nr;

        res += is_div(nr);
    }

    ofstream fout("primxxl.out");

    fout << res;
}


// ID: #2332.
