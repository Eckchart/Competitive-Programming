#include <iostream>
using namespace std;
/* 1 <= n <= 1.000;
 * the 'n' read numbers
 * will have 9 figures at most.
 */
unsigned short int n;

int main()
{
    cin >> n;
    /* Necessary variable for the while block.
     * (If we would have read 'n' instead,
     * we would have got some problems
     * because the read values of 'n'
     * would interfere with the first and
     * principal value of 'n'.
     */
    int q;
    cin >> q;
    /* 'Output' variable (requested by the problem
     * (though, obviously, not mandatory (to declare))).
     */
    int MAX = q;
    /* It's one (n != 1) (and not 0 (n != 0)) because
     * 'q' has already been read once.
     */
    while (n != 1)
    {
        cin >> q;
        if (MAX < q) MAX = q;
        n -= 1;
    }
    cout << MAX;
    return 0;
}


// ID: #354.
