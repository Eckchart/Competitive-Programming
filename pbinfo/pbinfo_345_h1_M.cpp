#include <iostream>
#include <unordered_map>
using namespace std;
int A, B, C, D, n, x, m, y;
int res;
unordered_map<int, bool> a, b, verif;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> A >> B >> C >> D >> n >> x >> m >> y;

    int last = x;
    for (int i = 2; i <= n; ++i)
    {
        int cur = A + (last * C + D) % (B - A + 1);
        last = cur;
        a[cur] = 1;
    }

    last = y;
    for (int j = 2; j <= m; ++j)
    {
        int cur = A + (last * C + D) % (B - A + 1);
        last = cur;

        if (a[cur] && verif[cur] == 0)
        {
            ++res;
            verif[cur] = 1;
        }
    }

    cout << res;
}


// ID: #2627.