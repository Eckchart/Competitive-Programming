#include <iostream>
#include <vector>
using namespace std;
vector<pair<int, short>> fac_prime_facs[3];


bool is_prime(short n)
{
    if (n == 2 || n == 3)
    {
        return true;
    }
    if (n % 2 == 0 || n % 3 == 0 || n < 2)
    {
        return false;
    }

    for (short cand_fac = 5; cand_fac * cand_fac <= n; cand_fac += 6)
    {
        if (n % cand_fac == 0 || n % (cand_fac + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


void get_fac_prime_fac(const short &a, const short &index)
{
    fac_prime_facs[index].push_back({2, 0});
    short cur_pow = 2;
    while (cur_pow <= a)
    {
        fac_prime_facs[index].back().second += a / cur_pow;
        cur_pow *= 2;
    }
    
    for (short cand_prime = 3; cand_prime <= a; cand_prime += 2)
    {
        if (is_prime(cand_prime))
        {
            fac_prime_facs[index].push_back({cand_prime, 0});
            cur_pow = cand_prime;
            while (cur_pow <= a)
            {
                fac_prime_facs[index].back().second += a / cur_pow;
                cur_pow *= cand_prime;
            }
        }
    }
}


int multiply_primes()
{
    int res = 1;
    auto fast_exp = [&](int &a, short &b) -> void
    {
        while (b)
        {
            if (b % 2)
            {
                res *= a;
            }
            a *= a;
            b /= 2;
        }
    };

    for (auto &prime : fac_prime_facs[0])
    {
        fast_exp(prime.first, prime.second);
    }

    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    short N, M;
    while (cin >> N >> M && N)
    {
        get_fac_prime_fac(N, 0);
        get_fac_prime_fac(M, 1);
        get_fac_prime_fac(N - M, 2);

        if (M >= N - M)
        {
            for (short i = 0; i < fac_prime_facs[2].size(); ++i)
            {
                fac_prime_facs[1][i].second += fac_prime_facs[2][i].second;
            }
            for (short i = 0; i < fac_prime_facs[1].size(); ++i)
            {
                fac_prime_facs[0][i].second -= fac_prime_facs[1][i].second;
            }
        }
        else
        {
            for (short i = 0; i < fac_prime_facs[1].size(); ++i)
            {
                fac_prime_facs[2][i].second += fac_prime_facs[1][i].second;
            }
            for (short i = 0; i < fac_prime_facs[2].size(); ++i)
            {
                fac_prime_facs[0][i].second -= fac_prime_facs[2][i].second;
            }
        }

        cout << N << " things taken " << M << " at a time is " << multiply_primes() << " exactly.\n";

        // Reset.
        for (short i = 0; i < 3; ++i)
        {
            fac_prime_facs[i].clear();
        }
    }
}
