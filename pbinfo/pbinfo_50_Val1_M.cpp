#include <iostream>
#include <string>
using namespace std;
unsigned long long int n, m;  // 1 <= n <= m <= 20

int main()
{
    cin >> n >> m;
    unsigned long long int aux_m = m, aux_m2 = m;  // Needed auxiliaries for 'm'.

    // TOP PART:
    cout << "__";
    for (m -= 1; m > 0; m--) cout << "0_0_____";
    cout << "0_0___" << endl;

    // MIDDLE PART:
    /* If 'n' is 1, then only the top part gets shown (instead of the top and bottom one,
     * which is what would happen if I wouldn't condition those statements with 'if (n != 1))'.
     */
    if (n != 1)
    {
        /* It's '2' because the number of lines in the
         * middle part is 'n - 2' (which is easily deductible).
         */
        while (n > 2)
        {
            cout << "_";
            for (aux_m = 2*aux_m - 1; aux_m > 0; aux_m--) cout << "0___";
            cout << "0__" << endl;
            aux_m = aux_m2;  // So that the original 'm' won't be 0 after the first loop.
            n -= 1;
        }
    }

    // BOTTOM PART:
    if (n != 1) for (; aux_m2 > 0; aux_m2--) cout << "0_____0_";
    return 0;
}


// ID: #2574.