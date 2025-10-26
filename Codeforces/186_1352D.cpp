#include <iostream>
#include <deque>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
deque<int> nrs;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        for (int i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;

            nrs.emplace_back(nr);
        }

        int nr_moves = 0, alice = 0, bob = 0;
        int last_alice = 0, last_bob = 0;
        bool alice_turn = 1;
        while (!nrs.empty())
        {
            ++nr_moves;
            
            if (alice_turn)
            {
                while (!nrs.empty() && last_alice <= last_bob)
                {
                    alice += nrs.front();
                    last_alice += nrs.front();

                    nrs.pop_front();
                }

                last_bob = 0;
            }
            else
            {
                while (!nrs.empty() && last_bob <= last_alice)
                {
                    bob += nrs.back();
                    last_bob += nrs.back();

                    nrs.pop_back();
                }

                last_alice = 0;
            }

            alice_turn ^= 1;
        }

        cout << nr_moves << " " << alice << " " << bob << "\n";
    }
}
