#include <iostream>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, cnt = 0;
    string str;
    cin >> n >> str;

    char beg = str[0];
    for (int i = 1; i < str.size(); ++i)
    {
        while (i < str.size() && str[i] == beg)
        {
            ++cnt;
            ++i;
        }
        beg = str[i];
    }
    cout << cnt;
}
