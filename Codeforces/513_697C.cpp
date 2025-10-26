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
    cin.tie(0)->sync_with_stdio(0);

    int q;
    cin >> q;

    while (q--)    
    {
        int event;
        cin >> event;

        static map<pll, ll> cost;
        if (event == 1)
        {
            ll start_node, end_node, w;
            cin >> start_node >> end_node >> w;

            for ( ; end_node ^ start_node; end_node /= 2)
            {
                if (end_node < start_node)
                {
                    swap(start_node, end_node);
                }
                cost[{end_node / 2, end_node}] += w;
            }
        }
        else
        {
            ll start_node, end_node;
            cin >> start_node >> end_node;
            
            ll fee{};
            for ( ; end_node ^ start_node; end_node /= 2)
            {
                if (end_node < start_node)
                {
                    swap(start_node, end_node);
                }
                fee += cost[{end_node / 2, end_node}];
            }

            cout << fee << "\n";
        }
    }
}


// Crucial observation is that the (length of the) shortest path between 2 nodes in the described tree (a binary perfect tree)
// is logarithmic in the nr. of the nodes of the tree (which, in this case, is at most 10^18), so the (length of the) shortest
// path is at most log2(10^18) ~= 60; knowing this, everything else follows pretty nicely ;d
