#include <iostream>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e5;
int occ[MAX_NR + 1];


int main()
{
    ifstream cin("maxk.in");
    ofstream cout("maxk.out");

    int N, K;
    cin >> N >> K;

    int surplus = 0;
    while (N--)
    {
        int nr;
        cin >> nr;

        if (++occ[nr] > K)
        {
            ++surplus;
        }
    }

    cout << surplus;
} 
