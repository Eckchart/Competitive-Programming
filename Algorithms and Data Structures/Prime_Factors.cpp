#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    auto print_prime_facs = [](ull nr) -> void
    {
        vector<pair<ull, ull>> prime_facs;
        if (nr % 2 == 0)
        {
            prime_facs.emplace_back(2, 0);
            while (nr % 2 == 0)
            {
                ++prime_facs.back().second;
                nr /= 2;
            }
        }
        for (ull cand = 3; cand * cand <= nr; cand += 2)
        {
            int exp{};
            while (nr % cand == 0)
            {
                ++exp;
                nr /= cand;
            }
            if (exp)
            {
                prime_facs.emplace_back(cand, exp);
            }
        }
        if (nr != 1)
        {
            prime_facs.emplace_back(nr, 1);
        }

        const ull len = prime_facs.size();
        if (len == 1 && prime_facs.front().second == 1)
        {
            cout << "Your number is prime.\n";
            return;
        }

        cout << "Your number's prime factors are:\n[";
        for (ull i = 0; i + 1 < len; ++i)
        {
            printf("{%llu, %llu}, ", prime_facs[i].first, prime_facs[i].second);
        }
        printf("{%llu, %llu}]\n\n", prime_facs.back().first, prime_facs.back().second);
    };

    cout << "Enter '0' to exit.\n\n";
    while (true)
    {
        cout << "Enter your number: ";
        ull nr;
        cin >> nr;

        if (nr == 0)
        {
            cout << "Exited successfully.";
            return 0;
        }
        if (nr == 1)
        {
            cout << "1's only factor is 1 itself, which is neither prime nor composite, therefore 1 does not have any prime factors.\n\n";
            continue;
        }

        print_prime_facs(nr);
    }
}
