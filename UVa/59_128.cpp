#include <iostream>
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
#include <cctype>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int g = 34943;


inline int my_mod(const LL &a, const int &m = g)
{
    return (a % m + m) % m;
}


int main()
{
    cin.sync_with_stdio(0);

    string str_mess;
    while (getline(cin, str_mess) && str_mess.front() != '#')
    {
        LL m = 0;
        for (const char &chr : str_mess)
        {
            // 'm << 8' "makes place" for the current byte.
            m = my_mod((m << 8) + chr);
        }
        // 'm << 16' "makes place" for the 2-byte CRC.
        // Btw, 'm << 16' might surpass 2^31 - 1 (34942 * 2^16 = (g - 1) * 2^16 > 2^31 - 1),
        // so I've just made 'm' of type long long.
        m = my_mod(m << 16);

        // Formula is obtained from the fact that (m * 2^16 + CRC) % g = 0 (basically I
        // think that 'm * 2^16 + CRC' is the equivalent operation of concatenating 'm'
        // with 'CRC', 2 being the base of the 2 numbers ('m' and 'CRC'), also see note
        // at the end of the program).
        // Btw, we don't need to take care of a negative modulus (and "manually" make it
        // positive) if we instead do 'CRC = (g - m) % g', and that's equivalent to what
        // we have below because the below is equivalent to (0 - m) % g, and since
        // 0 % g = g % g, we'll obtain (g - m) % g, which is what we were searching for.
        int CRC = my_mod(-m);
        cout.flags(ios::uppercase | ios::hex);
        // Eliminates last/second byte (to only output the first byte), from left-to-right.
        cout << setfill('0') << setw(2) << (CRC >> 8) << " ";

        // Gets the last/second (from left-to-right) byte, to output it only.
        cout << setfill('0') << setw(2) << CRC % 256 << "\n";
    }
}
