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


class LogiciansAndBeer
{
public:
    int bringBeer(string responses)
    {
        const int len = responses.size();

        int last_ques_idx{-1};
        for (int i = 0; i < len; ++i)
        {
            if (responses[i] == '?')
            {
                last_ques_idx = i;
            }
        }

        if (string(last_ques_idx + 1, '?') + "+" == responses)
        {
            return len;
        }
        if (string(last_ques_idx + 1, '?') + string(max(1, len - last_ques_idx - 1), '-') == responses)
        {
            return last_ques_idx + 1;
        }

        return -1;
    }
};
