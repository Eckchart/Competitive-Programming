#include <iostream>
#include <cmath>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short t;
    cin >> t;

    while (t--)    
    {
        short n;
        cin >> n;

        // Since the resulting number is the number of perfect squares in the range [1, n],
        // you may as well just output sqrt(n) itself, which is in fact also the number of
        // perfect squares in the range [1, n].
        cout << sqrt(n) << "\n";
    }
}


// Note: This problem is in fact from the UVA ICPC Live Archive, but I'm including
// it here, since it seems that the two are quite similar and just mostly part of
// the same thing.
