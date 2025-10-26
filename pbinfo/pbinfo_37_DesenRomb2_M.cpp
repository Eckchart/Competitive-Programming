#include <iostream>
using namespace std;
int n;  // 1 <= n <= 10

int main()
{
    cin >> n;
    int a, b, q, r, z;  // (Necessary variables) for the TOP and MIDDLE parts.
    int e, f, x, y;  // (Necessary variables) for the BOTTOM part.
    int aux_n = n;
    int aux_n2 = n;

    // Need auxiliaries of 'n' for the BOTTOM part.
    int aux_n3 = n;
    int aux_n4 = n;

    // TOP PART:
    for (q = 0, aux_n2 = 1; q < n - 1; q++, aux_n--, aux_n2 += 2)
    {
        for (a = 0; a < aux_n - 1; a++) cout << "#";
        for (b = 0; b < 2*aux_n2 - 1; b += 2) cout << "*";
        for (r = 0; r < aux_n - 1; r++) cout << "#";
        cout << "\n";
    }

    // MIDDLE PART:
    for (z = 0; z < 2*n - 1; z++) cout << "*";
    cout << "\n";  // So that the bottom part doesn't begin on the same line as the middle one.

    // BOTTOM PART:
    for (e = 0; e < n - 1; e++, aux_n3--, aux_n4--)
    {
        // e + 1 because this one DOES begin with a '#'...
        for (y = 0; y < e + 1; y++) cout << "#";
        for (f = 0; f < 2*aux_n4 - 3; f++) cout << "*";
        for (x = 0; x < e + 1; x++) cout << "#";
        cout << "\n";
    }
    return 0;
}


// ID: #1405.