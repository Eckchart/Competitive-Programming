#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
int max_a, max_b, c;


int gcd(int a, int b)
{
    while (b)
    {
        const int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


pi get_pour_res(const int cur_a, const int cur_b, const bool option)
{
    switch (option)
    {
    case 0:
        if (max_b - cur_b > cur_a)
        {
            return {0, cur_a + cur_b};
        }
        return {cur_a - (max_b - cur_b), max_b};
    
    default:
        if (max_a - cur_a > cur_b)
        {
            return {cur_b + cur_a, 0};
        }
        return {max_a, cur_b - (max_a - cur_a)};
    }
}


struct State
{
    int a, b, nr_moves;

    State(const int given_a = 0, const int given_b = 0, const int given_nr_moves = 0)
    {
        a = given_a;
        b = given_b;
        nr_moves = given_nr_moves;
    }
};


int bfs()
{
    queue<State> states;
    states.emplace(State());
    
    map<pi, bool> was_visited;
    while (true)
    {
        const State cur_state = states.front();
        states.pop();
        if (was_visited[{cur_state.a, cur_state.b}])
        {
            continue;
        }
        was_visited[{cur_state.a, cur_state.b}] = true;

        if (cur_state.b == c || cur_state.a == c)
        {
            return cur_state.nr_moves;
        }

        // Fill 'b'.
        states.emplace(State(cur_state.a, max_b, cur_state.nr_moves + 1));
        // Fill 'a'.
        states.emplace(State(max_a, cur_state.b, cur_state.nr_moves + 1));
        // Empty 'b'.
        states.emplace(State(cur_state.a, 0, cur_state.nr_moves + 1));
        // Empty 'a'.
        states.emplace(State(0, cur_state.b, cur_state.nr_moves + 1));
        // Pour 'a' into 'b'.
        const auto ab_res{get_pour_res(cur_state.a, cur_state.b, 0)};
        states.emplace(State(ab_res.first, ab_res.second, cur_state.nr_moves + 1));
        // Pour 'b' into 'a'.
        const auto ba_res{get_pour_res(cur_state.a, cur_state.b, 1)};
        states.emplace(State(ba_res.first, ba_res.second, cur_state.nr_moves + 1));
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        cin >> max_a >> max_b >> c;

        if (max(max_a, max_b) < c || c % gcd(max_a, max_b))
        {
            cout << "-1\n";
            continue;
        }
        cout << bfs() << "\n";
    }
}
