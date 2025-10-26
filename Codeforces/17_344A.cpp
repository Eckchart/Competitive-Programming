#include <iostream>
#include <string>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n, nr_groups = 0;
    string str;
    vector<string> strs;

    cin >> n;
    strs.reserve(n);
    while (n--)
    {
        cin >> str;
        strs.emplace_back(str);
    }
    for (int i = 1; i < strs.size(); ++i)
    {
        if (strs[i] != strs[i - 1])
        {
            ++nr_groups;
        }
    }
    cout << ++nr_groups;
}
