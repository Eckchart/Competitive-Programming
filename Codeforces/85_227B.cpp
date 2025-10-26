#include <iostream>
#include <unordered_map>
using namespace std;
using LL = long long;
unordered_map<int, int> pos;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    for (int i = 1; i <= n; ++i)
    {
        int nr;
        cin >> nr;

        pos[nr] = i;
    }

    int m;
    cin >> m;

    LL comp_Vasya = 0, comp_Petya = 0;
    while (m--)
    {
        int query;
        cin >> query;

        comp_Vasya += pos[query];
        comp_Petya += n - pos[query] + 1;
    }

    cout << comp_Vasya << " " << comp_Petya;
}