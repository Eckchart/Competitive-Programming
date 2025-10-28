#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>
using namespace std;


short gcd(short a, short b)
{
    while (b)
    {
        short aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    cin.sync_with_stdio(0);

    short N;
    while (cin >> N && N)
    {
        vector<short> nrs;
        for (short i = 0; i < N; ++i)
        {
            short nr;
            cin >> nr;

            nrs.emplace_back(nr);
        }

        short nr_coprime_pairs = 0;
        for (short i = 0; i < N; ++i)
        {
            for (short j = i + 1; j < N; ++j)
            {
                if (gcd(nrs[i], nrs[j]) == 1)
                {
                    ++nr_coprime_pairs;
                }
            }
        }

        if (nr_coprime_pairs == 0)
        {
            cout << "No estimate for this data set.\n";
        }
        else
        {
            // Numerator comes from '6 * (N * (N - 1)) / 2'.
            // You need to have either the numerator or denominator (or both) be a real type,
            // otherwise if the fraction doesn't result in a natural number, you'll get erroneous
            // results.
            cout << setprecision(6) << fixed << sqrt((3.0 * (N * (N - 1))) / nr_coprime_pairs) << "\n";
        }
    }
}
