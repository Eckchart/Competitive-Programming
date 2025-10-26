#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    string str1, str2;
    cin >> str1 >> str2;
    transform(begin(str1), end(str1), begin(str1), ::tolower);
    transform(begin(str2), end(str2), begin(str2), ::tolower);

    for (int i = 0; i < str1.size(); ++i)
    {
        if (str1[i] < str2[i])
        {
            cout << -1;
            return 0;
        }
        else if (str1[i] > str2[i])
        {
            cout << 1;
            return 0;
        }
    }
    cout << 0;
}
