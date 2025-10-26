#include <iostream>
#include <algorithm>
using namespace std;


int euclid(int a, int b)
{
    int aux;
    while (b != 0)
    {
        aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int Y, W, gcd, num, denom = 6;
    cin >> Y >> W;
    num = 6 - max(Y, W) + 1;
    gcd = euclid(num, denom);

    cout << num / gcd << "/" << denom / gcd;
}
