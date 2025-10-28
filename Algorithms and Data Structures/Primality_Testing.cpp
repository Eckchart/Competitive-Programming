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
    auto is_prime = [](const ull nr) -> bool
    {
        if (nr == 2 || nr == 3)
        {
            return true;
        }
        if (nr % 2 == 0 || nr % 3 == 0 || nr < 2)
        {
            return false;
        }
        for (ull i = 5; i * i <= nr; i += 6)
        {
            if (nr % i == 0 || nr % (i + 2) == 0)
            {
                return false;
            }
        }
        return true;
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
            cout << "1 is neither prime nor composite.\n\n";
            continue;
        }

        cout << (is_prime(nr) ? "Your number is prime.\n\n" : "Your number is not prime.\n\n");
    }
}
