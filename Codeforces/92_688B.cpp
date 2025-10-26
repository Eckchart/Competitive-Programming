#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    string n;
    cin >> n;

    cout << n;
    reverse(begin(n), end(n));
    cout << n;
}