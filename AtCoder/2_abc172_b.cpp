#include <iostream>
#include <string>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    string S, T;
    cin >> S >> T;

    int res = 0;
    for (int i = 0; i < S.size(); ++i)
    {
        if (S[i] != T[i])
        {
            ++res;
        }
    }

    cout << res;
}
