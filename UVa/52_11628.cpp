#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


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


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    while (cin >> n >> m && (n != 0 || m != 0))
    {
        vector<int> nr_tickets_last(n + 1);
        
        int tot_tickets_last_round = 0;
        for (int part = 1; part <= n; ++part)
        {
            for (int i = 0; i < m - 1; ++i)
            {
                static int useless;
                cin >> useless;
            }

            static int last_round_nr_tickets;
            cin >> last_round_nr_tickets;
            tot_tickets_last_round += last_round_nr_tickets;
            nr_tickets_last[part] = last_round_nr_tickets;
        }

        for (int part = 1; part <= n; ++part)
        {
            int _gcd = gcd(nr_tickets_last[part], tot_tickets_last_round);
            cout << nr_tickets_last[part] / _gcd << " / " << tot_tickets_last_round / _gcd << "\n";
        }
    }
}
