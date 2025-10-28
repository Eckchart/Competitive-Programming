#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
typedef pair<int, int> pii;


void set_next(pii &cur_time)
{
    const int h = cur_time.first, m = cur_time.second;
    
    if (m + 1 == 60)
    {
        if (h + 1 == 24)
        {
            cur_time = {0, 0};
        }
        else
        {
            cur_time = {h + 1, 0};
        }
    }
    else
    {
        cur_time = {h, m + 1};
    }
}


int main()
{
    ifstream cin("consiliu.in");
    ofstream cout("consiliu.out");

    int N;
    cin >> N;

    int cnt[24][60]{};
    for (int i = 0; i < N; ++i)
    {
        int hs, ms, hf, mf;
        cin >> hs >> ms >> hf >> mf;

        pii cur_time{hs, ms};
        do
        {
            ++cnt[cur_time.first][cur_time.second];
            set_next(cur_time);
        } while (cur_time != make_pair(hf, mf));
    }

    int res = 0;
    pii cur_time{0, 0};
    do
    {
        res += cnt[cur_time.first][cur_time.second] == N;
        set_next(cur_time);
    } while (cur_time != make_pair(0, 0));

    cout << res;
}
