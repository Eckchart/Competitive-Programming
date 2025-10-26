#include <iostream>
#include <unordered_map>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);


    short n;
    cin >> n;
    // Could have also used an std::vector, but I figured an std::unordered_map
    // were more "logical" (to use) for this problem; it's pretty much the same, anyway.
    unordered_map<short, short> places(n + 1);

    for (short i = 1, p; i <= n; ++i)
    {
        cin >> p;
        places[p] = i;
    }
    
    for (short i = 1; i <= n; ++i)
    {
        cout << places[i] << " ";
    }
}

