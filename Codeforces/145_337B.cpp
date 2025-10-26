#include <iostream>
using namespace std;


int gcd(int a, int b)
{
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }

    return a;
}


int main()
{
    cin.sync_with_stdio(0);

    int a, b, c, d;
    cin >> a >> b >> c >> d;

    if (a * d > b * c)
    {
        int num = a * d - b * c, denom = a * d;
        int their_gcd = gcd(num, denom);
        num /= their_gcd;
        denom /= their_gcd;

        cout << num << "/" << denom;
    }
    else
    {
        int num = b * c - a * d, denom = b * c;
        int their_gcd = gcd(num, denom);
        num /= their_gcd;
        denom /= their_gcd;

        cout << num << "/" << denom;
    }
}