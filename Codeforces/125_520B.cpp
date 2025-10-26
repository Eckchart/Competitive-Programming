#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;

    if (n >= m)
    {
        cout << n - m;
        return 0;
    }

    int nr_pushes = 0;
    while (m != n)
    {
        while (m % 2 == 0)
        {
            m /= 2;
            ++nr_pushes;
            if (m <= n)
            {
                cout << nr_pushes + n - m;
                return 0;
            }
        }
        ++m;
        ++nr_pushes;
    }

    cout << nr_pushes;
}