#include <iostream>
#include <string>
using namespace std;
/* 1 <= c <= 4;
 * 1 <= n <= 9.
 */
int c, n;

int main()
{
    cin >> c >> n;
    int a, b, d, r, q, s, x, y, z;

    // SQUARE:
    if (c == 1)
    {
        for (a = 1; a < n + 1; a++)
        {
            for (b = 0; b < n; b++) cout << to_string(a);
            cout << "\n";
        }

    }
    // Needed auxiliaries for n.
    int aux_n = n;
    int aux_n2 = n;
    int aux_n3 = n;
    int aux_n4 = n;
    int aux_n5 = n;
    int aux_n6 = n;

    // RHOMBUS:
    if (c == 2)
    {
        // TOP PART:
        for (d = 1, aux_n = 1; d < n; d++, aux_n += 2, aux_n2--)
        {
            for (q = 0; q < aux_n2 - 1; q++) cout << " ";
            for (r = 0; r < 2*aux_n - 1; r += 2) cout << to_string(d);
            cout << "\n";
        }

        // MIDDLE PART:
        for (s = 0; s < 2*n - 1; s++)
            cout << to_string(d);

        /* Reusing 'd' for the bottom part, but I need it
         * to be 1 less than itself, so that I get 4's, not 5's.
         */
        d -= 1;
        cout << "\n";  // So that the bottom part doesn't begin on the same line as the middle one.

        // BOTTOM PART:
        for (x = 1; x < n; x++, d--, aux_n3--)
        {
            for (y = 0; y < x; y++) cout << " ";
            for (z = 0; z < 2*aux_n3 - 3; z++) cout << to_string(d);
            cout << "\n";
        }
    }
    int j, k, l, m, o, p;  // Variables for c > 2.

    // RECTANGLE:
    if (c == 3)
    {
        for (j = 1; j < n + 1; j++)
        {
            for (k = 0; k < 2*n; k++) cout << to_string(j);
            cout << "\n";
        }
    }

    // ISOCELES TRIANGLE:
    if (c == 4)
    {
        // TOP PART:
        for (l = 1, aux_n5 = 1; l < n; l++, aux_n4--, aux_n5++)
        {
            for (m = 1; m < aux_n4; m++) cout << " ";
            for (o = 0; o < 2*aux_n5 - 1; o++) cout << to_string(l);
            cout << "\n";
        }

        // MIDDLE PART:
        for (p = 0; p < 2*aux_n6 - 1; p++) cout << to_string(aux_n6);
    }
    return 0;
}


// ID: #1412.

/* It would've also been correct too if you hadn't
 * transformed the integers into strings (because we were supposed
 * to write integers, regardless if they're treated as strings or not).
 */
