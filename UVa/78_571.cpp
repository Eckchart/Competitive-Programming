#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
int max_A, max_B, cur_A, cur_B, N;


void fill(const bool option)
{
    switch (option)
    {
    case 0:
        cout << "fill A\n";
        cur_A = max_A;
        break;
    
    default:
        cout << "fill B\n";
        cur_B = max_B;
    }
}


void empty(const bool option)
{
    switch (option)
    {
    case 0:
        cout << "empty A\n";
        cur_A = 0;
        break;

    default:
        cout << "empty B\n";
        cur_B = 0;
    }
}


// 0 if 'A' is first, else 1.
void pour(const bool option)
{
    switch (option)
    {
    case 0:
    {
        cout << "pour A B\n";
        const int aux_A = cur_A;
        cur_A = max(0, cur_A + cur_B - max_B);
        cur_B = min(max_B, aux_A + cur_B);
        break;
    }

    default:
    {
        cout << "pour B A\n";
        const int aux_B = cur_B;
        cur_B = max(0, cur_A + cur_B - max_A);
        cur_A = min(max_A, aux_B + cur_A);
    }
    }
}


inline void succ()
{
    cout << "success\n";
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    while (cin >> max_A >> max_B >> N)
    {
        if (N == max_B)
        {
            fill(1);
            succ();

            cur_B = 0;
            continue;
        }
        
        bool found_sol = false;
        fill(1);
        while (true)
        {
            while (cur_B >= cur_A)
            {
                if (cur_A == max_A)
                {
                    empty(0);
                }
                pour(1);

                if (cur_B == N)
                {
                    found_sol = true;
                    break;
                }
            }
            if (found_sol)
            {
                break;
            }

            empty(0);
            pour(1);
            fill(1);
        }

        succ();

        cur_A = cur_B = 0;
    }
}
