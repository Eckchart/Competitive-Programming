#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int upper = 0, lower = 0;
    string str;
    cin >> str;

    for (auto e : str)
    {
        if (e >= 'a')
        {
            ++lower;
        }
        else
        {
            ++upper;
        }
    }
    if (lower >= upper)
    {
        transform(begin(str), end(str), begin(str), ::tolower);
    }
    else
    {
        transform(begin(str), end(str), begin(str), ::toupper);
    }
    
    cout << str;
}
