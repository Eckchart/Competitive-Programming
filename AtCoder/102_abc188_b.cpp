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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    vector<int> first_vec(N);
    for (int &coord : first_vec)
    {
        cin >> coord;
    }

    int res{};
    for (int i = 0; i < N; ++i)
    {
        int B;
        cin >> B;

        res += first_vec[i] * B;
    }

    cout << (res ? "No" : "Yes");
}
