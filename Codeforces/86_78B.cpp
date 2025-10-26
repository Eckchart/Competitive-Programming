#include <iostream>
#include <unordered_map>
using namespace std;
const char colours[] = "ROYG";


int main()
{
    cin.sync_with_stdio(0);

    short n;
    cin >> n;

    short colour_ind = 0;
    for (short i = 0; i < n - 3; ++i)
    {
        cout << colours[(colour_ind++) % 4];
    }

    cout << "BIV";
}