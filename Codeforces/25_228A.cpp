#include <iostream>
#include <unordered_set>
using namespace std;
unordered_set<int> horseshoes;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int nr;
    for (int i = 0; i < 4; ++i)
    {
        cin >> nr;
        horseshoes.insert(nr);
    }

    cout << 4 - horseshoes.size();
}
