#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    long long n, a, b;
    cin >> n >> a >> b;

    while (n--)
    {
        long long nr;
        cin >> nr;
        
        // Note: since q = r * floor(q / r)  + q % r => q % r = q - r * floor(q / r),
        // for some integers q, r, we have, in our case, that 'a * nr -  b * ((a * nr) / b)' =
        // = '(a * nr) % b'.
        cout << ((a * nr) % b) / a << " ";
    }
}