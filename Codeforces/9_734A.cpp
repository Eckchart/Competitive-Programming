#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    string str;
    cin >> n >> str;
    int anton = count(begin(str), end(str), 'A');
    if (anton > n - anton)
    {
        cout << "Anton";
    }
    else if (anton < n - anton)
    {
        cout << "Danik";
    }
    else
    {
        cout << "Friendship";
    }
}
