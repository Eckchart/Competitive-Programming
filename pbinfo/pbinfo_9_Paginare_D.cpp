#include <iostream>
using namespace std;
/* 1 <= n <= pow(10, 9);
 * 'P' = the number of PAGES of the last volume.
 */
long long int n, P;

int main()
{
    cin >> n;
    /* 'V' = the number of volumes (which CONTAINS 300 pages);
     * thus, 300 pages = 792 figures BECAUSE:
     * for the first 9 pages we only need 9 FIGURES;
     * for the pages 10-99 (INCLUDING NUMBER 10,
     * WHICH MAKES IT 90 PAGES IN TOTAL) we need
     * 2 * 90 (= 180) FIGURES (BECAUSE EACH PAGE HAS A NUMBER
     * COMPOSED OF 2 FIGURES); for the pages 100-300 (INCLUDING
     * NUMBER 100, WHICH MAKES IT 301 PAGES IN TOTAL) we need
     * 3 * 101 (= 603) FIGURES (BECAUSE EACH PAGE HAS A NUMBER
     * COMPOSED OF 3 FIGURES). And so, we get 9 + 180 + 603 =
     * = 792 FIGURES for THE FIRST 300 pages of a book or for anything
     * we number. In our case, ONE volume has 300 pages, so we need
     * 792 FIGURES to number ONE volume (but that DOESN'T mean THERE IS
     * A FIXED number of FIGURES we need to number ANY POSSIBLE PAGE - IT DEPENDS.).
     * Also, the "+ 1" is there too because it is implied that we always have at least
     * ONE volume when it ISN'T impossible to number 'y' pages using 'n' figures.
     * For instance, if the number of figures (n) is 792, we'll have TWO VOLUMES,
     * the number of pages of the LAST VOLUME being 0, THE FIRST VOLUME HAVING
     * 300 PAGES AND THE LAST HAVING 0 PAGES: 300 + 0 = 300, SO 300 PAGES IN TOTAL.
     * Ergo, why "+ 1" is "implied".
     */
    long long int V = n/792 + 1;  // TL;DR: 'V' = the number of (ALL the) volumes.
    /* This next expression tells us the number of FIGURES of the LAST VOLUME:
     * since a VOLUME has 792 figures at MOST, this operation won't exceed the
     * number 300 (since that's like a property/thing of the '%' operator).
     */
    n %= 792;  // TL;DR: 'n%792' = the number of figures of the LAST volume.

    /* The '1' in '1*9' or the '2' in '2*90' represent the fact that these
     * pages require 1, and respectively 2 figures in order to be numbered
     */
    if (n - 9 > 2*90)
    {
        if ((n - 1*9 - 2*90)%3 != 0) cout << "IMPOSIBIL";
        else
        {
            P = (n - 1*9 - 2*90)/3 + 9 + 90;
            cout << V << " " << P;
        }
    }
    if (n - 9 <= 2*90)
    {
        if (n <= 9)
        {
            /* Basically, the problem was that ONE volume has *300* pages,
             * which actually also means the 300th page, so NOT mod 300 but mod 301,
             * which honestly (perhaps for whatever reason) wasn't THAT evident
             * to me and so I thought that it requested the former (mod 300).
             * Other than that, the line should be self-evident in why it is so.
             */
            if (n == 0) cout << V - 1 << " " << 300;
            else
            {
                P = n;
                cout << V << " " << P;
            }
        }
        if ((n - 9)%2 != 0 && n > 9) cout << "IMPOSIBIL";
        if ((n - 9)%2 == 0 && n > 9)
        {
            P = (n - 1*9)/2 + 9;
            cout << V << " " << P;
        }
    }
    return 0;
}


// ID: #1002.