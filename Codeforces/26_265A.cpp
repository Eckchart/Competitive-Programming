#include <iostream>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s, t;
    int index = 1;
    cin >> s >> t;

    for (int i = 0; i < t.size(); ++i)
    {
        if (t[i] == s[index - 1])
        {
            ++index;
        }
    }

    cout << index;
}