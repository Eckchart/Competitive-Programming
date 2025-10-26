#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, t, k, d;
    cin >> n >> t >> k >> d;

    int nr_cakes_after_d_mins = d / t * k;

    if (n - nr_cakes_after_d_mins > k)
    {
        cout << "YES";
    }
    else
    {
        cout << "NO";
    }
}
