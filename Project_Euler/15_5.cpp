#include <iostream>
#include <chrono>
using namespace std;
using LL = long long;
const LL MAT_SIZE = 20;
LL mem[MAT_SIZE + 1][MAT_SIZE + 1];


inline bool is_in_matrix(const LL &x, const LL &y)
{
    return x >= 0 && x <= MAT_SIZE && y >= 0 && y <= MAT_SIZE;
}


LL solve(const LL &x, const LL &y)
{
    if (x == MAT_SIZE && y == MAT_SIZE)  // base case
    {
        return 1;
    }

    if (!is_in_matrix(x, y))  // invalid case
    {
        return 0;
    }

    LL &res = mem[x][y];
    if (res != 0)
    {
        return res;
    }

    res += solve(x + 1, y);
    res += solve(x, y + 1);

    return res;
}


int main()
{
    auto start = chrono::high_resolution_clock::now();

    cout << solve(0, 0);

    auto end = chrono::high_resolution_clock::now();

    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "\nDURATION: " << duration.count() << " milliseconds.";
}
