#include <iostream>
#include <cstring>
using namespace std;
using big_nr = short[201];


void Add(big_nr x, big_nr y)
{
    short carry = 0;
    if (x[0] < y[0])
    {
        x[0] = y[0];
    }
    for (short i = 1; i <= x[0]; ++i, carry /= 10)
    {
        carry += x[i] + y[i];
        x[i] = carry % 10;
    }
    if (carry == 1)
    {
        x[++x[0]] = carry;
    }
}


int main()
{
    cin.sync_with_stdio(0);

    short N;
    cin >> N;

    char line[402];
    cin.getline(line, 1);

    while (N--)
    {
        big_nr a, b;
        memset(a, 0, sizeof a);
        memset(b, 0, sizeof b);

        cin.getline(line, 402);
        short i;
        for (i = 0; line[i] != ' '; ++i)
        {
            a[++a[0]] = line[i] - '0';
        }
        for (++i; line[i]; ++i)
        {
            b[++b[0]] = line[i] - '0';
        }

        // Get rid of trailing zeroes:
        while (a[a[0]] == 0)
        {
            --a[0];
        }
        while (b[b[0]] == 0)
        {
            --b[0];
        }

        Add(a, b);
        
        // Skip trailing zeroes (sum isn't allowed to have trailing zeroes either).
        for (i = 1; a[i] == 0; ++i);

        // The problem requested that we show the sum reversed as well.
        for (; i <= a[0]; ++i)
        {
            cout << a[i];
        }
        cout << "\n";
    }
}
