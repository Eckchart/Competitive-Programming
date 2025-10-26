#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("dreptunghiuri.in");
    ofstream cout("dreptunghiuri.out");

    int n;
    cin >> n;

    unordered_set<int> unique_x{0}, unique_y{0};
    for (auto &container : vector<unordered_set<int>>{unique_x, unique_y})
    {
        container.reserve(4 * n);
        container.max_load_factor(0.25);
    }
    while (n--)
    {
        int x, y;
        cin >> x >> y;
        
        unique_x.emplace(x);
        unique_y.emplace(y);
    }

    cout << (unique_x.size() - 1) * (unique_y.size() - 1);
}
