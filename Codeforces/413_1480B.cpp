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

    int t;
    cin >> t;

    while (t--)
    {
        int A, B, n;
        cin >> A >> B >> n;

        vector<int> a(n);
        for (auto &ap : a)
        {
            cin >> ap;
        }
        vector<int> b(n);
        for (auto &hp : b)
        {
            cin >> hp;
        }

        int max_attack{};
        ll tot_hp_loss{};
        for (int i = 0; i < n; ++i)
        {
            const int when_monster_dies = (b[i] + A - 1) / A;
            tot_hp_loss += (ll)a[i] * when_monster_dies;
            max_attack = max(max_attack, a[i]);
        }

        // CAREFUL: this is the hero's HP before the last *ATTACK*, *NOT*
        // the last *FIGHT* with a monster; if you really understand this,
        // and think for a bit, you'll also see that it's correct to take the
        // maximum attack of a monster and subtract it from the total hp loss,
        // and then subtract all of that from 'B' to get the highest possible
        // HP before the last attack for the hero.
        const ll hp_before_last_ATTACK = B - (tot_hp_loss - max_attack);
        cout << (hp_before_last_ATTACK > 0 ? "YES\n" : "NO\n");
    }
}
