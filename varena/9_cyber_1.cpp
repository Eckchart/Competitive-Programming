#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;


bool is_prime(const int a)
{
    if (a == 2 || a == 3)
    {
        return true;
    }
    if (a % 2 == 0 || a % 3 == 0 || a < 2)
    {
        return false;
    }
    for (int i = 5; i * i <= a; i += 6)
    {
        if (a % i == 0 || a % (i + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


int main()
{
    ifstream cin("cyber.in");
    ofstream cout("cyber.out");

    int nr_vals;
    cin >> nr_vals;

    vector<int> nrs(nr_vals);
    for (int &nr : nrs)
    {
        cin >> nr;
    }
    sort(begin(nrs), end(nrs));

    int div_nr = nrs[1] - nrs[0], cand_nr = 0;
    for (int i = 1; i * i <= div_nr; ++i)
    {
        if (div_nr % i == 0)
        {
            /* assert(nrs[1] % i == nrs[0] % i); */
            if (i <= nrs[0] && (nr_vals == 2 || nrs[1] % i == nrs[2] % i))
            {
                cand_nr = max(cand_nr, i);
            }
            const int other_fac = div_nr / i;
            if (other_fac <= nrs[0] && (nr_vals == 2 || nrs[1] % other_fac == nrs[2] % other_fac))
            {
                cand_nr = max(cand_nr, other_fac);
            }
        }
    }

    int sec_nr = cand_nr;
    for (; sec_nr && !is_prime(sec_nr); --sec_nr)
        ;
    
    cout << cand_nr << "\n" << sec_nr;
}


// ROBERT (V1, and best one, imo).


// The solution http://varena.ro/job_detail/481439?action=view-source actually gives an incorrect result for the test:
/* 3
 * 25
 * 121
 * 2665
 * It gives:
 * 1
 * 0
 * instead of
 * 24
 * 23
 */
// Here's an actually correct solution completely based on the idea above:

/*

#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;


bool is_prime(const int a)
{
    if (a == 2 || a == 3)
    {
        return true;
    }
    if (a % 2 == 0 || a % 3 == 0 || a < 2)
    {
        return false;
    }
    for (int i = 5; i * i <= a; i += 6)
    {
        if (a % i == 0 || a % (i + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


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
    ifstream cin("cyber.in");
    ofstream cout("cyber.out");

    int n, a, b, c;
    cin >> n;

    if (n == 2)
    {
        cin >> a >> b;

        int first_nr;
        // Though I don't know why this 'for' finds the result fast enough to fit the TL...
        // It seems the tests are really weak, since it (seems that it) should easily surpass the TL
        // for a test like:
        /* 2
         * 999999999
         * 1000000000
         *'/
        for (first_nr = min(a, b); a % first_nr != b % first_nr; --first_nr)
            ;
        cout << first_nr << "\n";

        for (; first_nr && !is_prime(first_nr); --first_nr)
            ;
        cout << first_nr;
    }
    else
    {
        cin >> a >> b >> c;

        const int dif1 = abs(a - b), dif2 = abs(b - c), min_nr = min({a, b, c});
        int first_nr;
        // Though I don't know why this 'for' finds the result fast enough to fit the TL either...
        // Perhaps it's the same as above here as well (i.e. weak test cases), but it seems a bit more unlikely
        // with the gcd stuff, although in any case a testcase where the program's runtime would surpass the TL
        // because of this 'for' seems to be harder to find..
        for (first_nr = min(gcd(dif1, dif2), min_nr); a % first_nr != b % first_nr || b % first_nr != c % first_nr; --first_nr)
            ;
        cout << first_nr << "\n";

        for (; first_nr && !is_prime(first_nr); --first_nr)
            ;
        cout << first_nr;
    }
}

*/
