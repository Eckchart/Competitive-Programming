#include <iostream>
#include <deque>
#include <vector>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
vector<pair<deque<int>, deque<int>>> states;


int main()
{
    cin.sync_with_stdio(0);

    int n, k1;
    cin >> n >> k1;

    deque<int> q1;
    for (int i = 0; i < k1; ++i)
    {
        int nr;
        cin >> nr;

        q1.emplace_back(nr);
    }

    int k2;
    cin >> k2;
    
    deque<int> q2;
    for (int i = 0; i < k2; ++i)
    {
        int nr;
        cin >> nr;

        q2.emplace_back(nr);
    }
    
    int nr_fights = 0;
    while (!q1.empty() && !q2.empty())
    {
        states.push_back({q1, q2});
        
        if (q1.front() > q2.front())
        {
            // Put opponent top cord to the bottom of the stack of current fight's winner.
            q1.emplace_back(q2.front());
            q2.pop_front();

            // Remove card at the top of the stack of who has the current
            // higher number, and put it at the bottom of the stack of who has
            // the current higher number (but all this *after* having put the opponent's
            // card at the bottom of the current fight's winner's stack).
            q1.emplace_back(q1.front());
            q1.pop_front();
        }
        else
        {
            q2.emplace_back(q1.front());
            q1.pop_front();

            q2.emplace_back(q2.front());
            q2.pop_front();
        }
        ++nr_fights;

        for (const auto &past_state : states)
        {
            if (q1 == past_state.first && q2 == past_state.second)
            {
                cout << "-1";
                return 0;
            }
        }
    }

    cout << nr_fights << " " << q1.empty() + 1;
}
