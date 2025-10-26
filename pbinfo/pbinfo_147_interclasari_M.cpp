#include <iostream>
#include <queue>
using namespace std;
priority_queue<int, vector<int>, greater<int>> nrs;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, sum = 0;
    cin >> n;

    if (n == 1)
    {
        cin >> n;
        cout << n;
        return 0;
    }

    while (n--)
    {
        short nr;
        cin >> nr;
        nrs.emplace(nr);
    }

    while (true)
    {
        int aux1, aux2;

        aux1 = nrs.top();
        nrs.pop();

        if (nrs.empty())
        {
            break;
        }

        aux2 = nrs.top();
        nrs.pop();

        sum += aux1 + aux2;

        nrs.emplace(aux1 + aux2);
    }

    cout << sum;
}


// ID: #2632.