#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline int sq(const int &a)
{
    return a * a;
}


int main()
{
    cin.sync_with_stdio(0);

    vector<int> sides(6);
    for (int &side : sides)
    {
        cin >> side;
    }

    cout << sq(sides[0] + sides[1] + sides[2]) - (sq(sides[0]) + sq(sides[2]) + sq(sides[4]));
}
