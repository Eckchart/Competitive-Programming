#include <iostream>
using namespace std;
unsigned long int n;  // 1 <= n <= 100.000

int main()
{
    cin >> n;
    /* If I had declared 'n' as being 'n/5 + 1' (or 'n/5'), that,
     * in some few cases, would have intersected with the 'if (n%5 == 0)'
     * statement, making it true instead of false. The consequence (of not
     * declaring any new variable equal to 'n/5 + 1' or 'n/5' (depending on the case)
     * is that there are 2 'if' statements for the while blocks.
     */
    if (n%5 != 0) cout << n/5 + 1 << "\n" << "NU" << "\n";
    if (n%5 == 0) cout << n/5 << "\n" << "DA" << "\n";

    /* (THE FINAL VALUE OF) 'q' represents the number of the row
     * on which the LAST type of flower (rocket or pansy)
     * in the CURRENT SEQUENCE is planted: if it's a
     * rocket, then the next 5 flowers planted on the NEXT
     * ONE row will be pansies and VICE-VERSA.
     *
     * (THE FINAL VALUE OF) 'r' shows how many number of times
     * the last sequence of rows of flowers is planted.
     * After the while block, we will need to subtract 'r' by
     * one, because the while block adds '1' to it one additional
     * time, which we don't want/need.
     */
    unsigned long int q, r;
    q = 0;
    r = 1;
    if (n%5 != 0)
    {
        while (q < n/5 + 1)  // 'n/5 + 1' represents the TOTAL number of rows (COMPLETED OR NOT).
        {
            q += r;
            r += 1;
        }
    }
    if (n%5 == 0)
    {
        while (q < n/5)  // 'n/5' represents the TOTAL number of rows (COMPLETED OR NOT).
        {
            q += r;
            r += 1;
        }
    }
    r -= 1;
    if (r%2 == 0) cout << "panselute";
    if (r%2 != 0) cout << "micsunele";
    return 0;
}


// ID: #560.