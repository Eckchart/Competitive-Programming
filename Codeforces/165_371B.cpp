#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
unordered_map<int, int> prime_fac_cnt[2];
int res;


void get_prime_fac(int &a, const bool &option)
{
    while (a % 2 == 0)
    {
        a /= 2;
        ++prime_fac_cnt[option][2];
    }

    for (int fac = 3; fac * fac <= a; fac += 2)
    {
        while (a % fac == 0)
        {
            a /= fac;
            ++prime_fac_cnt[option][fac];
        }
    }

    if (a > 1)
    {
        prime_fac_cnt[option][a] = 1;
    }

    if (option == 1)
    {
        for (const pii &prime : prime_fac_cnt[0])
        {
            if (prime.first <= 5)
            {
                res += max(prime.second, prime_fac_cnt[1][prime.first]) - min(prime.second, prime_fac_cnt[1][prime.first]);
            }
            else if (prime.second != prime_fac_cnt[1][prime.first])
            {
                cout << "-1";
                exit(0);
            }
        }
        for (const pii &prime : prime_fac_cnt[1])
        {
            if (prime.first <= 5 && prime_fac_cnt[0][prime.first] == 0)
            {
                res += prime.second;
            }
            else if (prime.first > 5 && prime.second != prime_fac_cnt[0][prime.first])
            {
                cout << "-1";
                exit(0);
            }
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int a, b;
    cin >> a >> b;

    for (int i = 0; i < 2; ++i)
    {
        prime_fac_cnt[i].reserve(4 * 9);
        prime_fac_cnt[i].max_load_factor(0.25);
    }

    get_prime_fac(a, 0);
    get_prime_fac(b, 1);

    cout << res;
}

