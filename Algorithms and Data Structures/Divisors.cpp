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
    // Prints the divisors of 'nr', including the trivial ones.
    auto print_divs = [](const ull nr) -> void
    {
        vector<ull> divs;
        ull nr_divs{};
        for (ull i = 1; i * i <= nr; ++i)
        {
            if (nr % i == 0)
            {
                divs.emplace_back(i);
                ++nr_divs;
                if (i * i != nr)
                {
                    divs.emplace_back(nr / i);
                    ++nr_divs;
                }
            }
        }
        if (nr_divs == 2)
        {
            cout << "Your number is prime.\n";
            return;
        }

        sort(begin(divs), end(divs));
        cout << "Your number's divisors are:\n[";
        for (ull i = 0; i + 1 < nr_divs; ++i)
        {
            cout << divs[i] << ", ";
        }
        cout << divs.back() << "]\n\n";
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

        print_divs(nr);
    }
}
