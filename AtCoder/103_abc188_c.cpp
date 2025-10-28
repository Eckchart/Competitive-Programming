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

    priority_queue<pi, vector<pi>, greater<pi>> contestants;
    for (int i = 0; i < (1 << N); ++i)
    {
        int nr;
        cin >> nr;

        contestants.push({i + 1, nr});
    }

    for (int i = 1; i < N; ++i)
    {
        priority_queue<pi, vector<pi>, greater<pi>> this_round_res; // *this*_*round*_*res*ult
        for (int j = 0; j < (1 << (N - i)); ++j)
        {
                /* assert(!contestants.empty()); */
            const pi contestant1 = contestants.top();
            contestants.pop();
                /* assert(!contestants.empty()); */
            const pi contestant2 = contestants.top();
            contestants.pop();

            this_round_res.emplace(contestant1.second > contestant2.second ? contestant1 : contestant2);
        }
        contestants.swap(this_round_res);
    }
    
        /* assert(!contestants.empty()); */
    const pi finalist1 = contestants.top();
    contestants.pop();
        /* assert(!contestants.empty()); */
    const pi finalist2 = contestants.top();

    cout << (finalist1.second > finalist2.second ? finalist2.first : finalist1.first);
}


// Much easier solution:

/*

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

    vector<int> nrs(1 << N);
    int max_nr{};
    for (int &nr : nrs)
    {
        cin >> nr;

        max_nr = max(max_nr, nr);
    }

    const int half = 1 << (N - 1);
    const auto it_max1 = max_element(begin(nrs), begin(nrs) + half);
    const auto it_max2 = max_element(begin(nrs) + half, end(nrs));
    cout << (*it_max1 == max_nr ? it_max2 : it_max1) - begin(nrs) + 1;
}

*/
