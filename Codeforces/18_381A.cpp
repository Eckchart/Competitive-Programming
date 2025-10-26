#include <iostream>
#include <deque>
#include <algorithm>
using namespace std;
int n, sereja, dima;
deque<int> nrs;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int nr;
    cin >> n;
    while (n--)
    {
        cin >> nr;
        nrs.emplace_back(nr);
    }

    bool sereja_turn = true;
    while (!nrs.empty())
    {
        int cur_max_end = max(nrs.back(), nrs.front());
        if (cur_max_end == nrs.back())
        {
            if (sereja_turn)
            {
                sereja += nrs.back();
                sereja_turn = false;
            }
            else
            {
                dima += nrs.back();
                sereja_turn = true;
            }
            nrs.pop_back();
        }
        else
        {
            if (sereja_turn)
            {
                sereja += nrs.front();
                sereja_turn = false;
            }
            else
            {
                dima += nrs.front();
                sereja_turn = true;
            }
            nrs.pop_front();
        }
    }
    cout << sereja << " " << dima;
}
