#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
///////////////////////////////


///////////////////////////////

// FLOYD'S CYCLE FINDING ALGORITHM.
// TIME COMPLEXITY: O(lambda + mu), where lambda = length of cycle, mu = first index of the first element of the cycle.
// SPACE COMPLEXITY: O(1).

///////////////////////////////


const int ARR_SIZE = 2e5;  // number of elements in the array.
vector<int> x(ARR_SIZE);  //  the array itself.


inline int get_next(const int nr)
{
    return x[nr];
}


pii floyd(const int x0)
{
    int tortoise = x0, hare = x0;

    // O(lambda), I think.
    do
    {
        tortoise = get_next(tortoise);
        hare = get_next(get_next(hare));
    } while (tortoise != hare);

    int mu = 0;
    tortoise = x0;  // Or 'hare = x0', doesn't really matter.
    // O(mu).
    while (tortoise != hare)
    {
        tortoise = get_next(tortoise);
        hare = get_next(hare);
        ++mu;
    }

    int lambda = 1;
    hare = get_next(tortoise);  // Or 'tortoise = get_next(hare)', doesn't really matter.
    // O(lambda).
    while (tortoise != hare)
    {
        hare = get_next(hare);
        ++lambda;
    }

    return {lambda, mu};
}


// Also see:
// - https://www.youtube.com/watch?v=9YTjXqqJEFE (cool proof that the 2 pointers will meet at the *beginning of the cycle*, after
//   resetting a pointer to the beginning of the array, and then traversing the array with both pointers at equal speed (i.e. 1 element));
// - https://en.wikipedia.org/wiki/Cycle_detection.
