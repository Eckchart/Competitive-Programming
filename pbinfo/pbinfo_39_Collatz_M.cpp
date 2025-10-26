#include <iostream>
using namespace std;
long long int n;  // 1 <= n <= pow(10, 6)

int main()
{
    cin >> n;
    /* (Referring to 'q') For counting how many terms there are in the sequence.
     * It's set to be '1' by default because by the time it
     * increases by 1 THE FIRST TIME, ONE transformation will
     * have ALREADY happened.
     */
    unsigned long q = 1;
    while (n != 1)
    {
        if (n%2 == 0) n /= 2;
        else (n = 3*n + 1);
        q += 1;
    }
    cout << q;
    return 0;
}


// ID: #654.

