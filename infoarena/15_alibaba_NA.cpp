#include "bits/stdc++.h"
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
    ifstream cin("alibaba.in");
    ofstream cout("alibaba.out");

    int N, K;
    string seq;
    cin >> N >> K >> seq;

    deque<char> cur_digs;
    int deque_size{};
    for (int i{}; i < N; ++i)
    {
        const auto dig = seq[i];
        
        if (cur_digs.empty())
        {
            cur_digs.emplace_back(dig);
            ++deque_size;
        }
        else if (dig > cur_digs.back())
        {
            while (deque_size && dig > cur_digs.back() && N - i + deque_size - 1 >= N - K)
            {
                cur_digs.pop_back();
                --deque_size;
            }
            cur_digs.emplace_back(dig);
            ++deque_size;
        }
        else if (deque_size < N - K)
        {
            cur_digs.emplace_back(dig);
            ++deque_size;
        }
    }

    int idx{};
    for ( ; idx < deque_size && cur_digs[idx] == '0'; ++idx)
        ;
    if (idx == deque_size)
    {
        cout << "0";
        return 0;
    }
    for ( ; idx < deque_size; ++idx)
    {
        cout << cur_digs[idx];
    }
}
