#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    int xor_all = 0;
    vector<int> nrs;
    for (int i = 0; i < N; ++i)
    {
        int nr;
        cin >> nr;

        xor_all ^= nr;
        nrs.emplace_back(nr);
    }
    
    for (const int nr : nrs)
    {
        // See https://img.atcoder.jp/abc171/editorial.pdf, explained
        // pretty nicely imho.
        cout << (xor_all ^ nr) << " ";
    }
}
