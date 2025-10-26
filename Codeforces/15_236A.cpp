#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;
unordered_set<char> a;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    string str;
    cin >> str;
    for (const char &chr : str)
    {
        a.insert(chr);
    }
    cout << (a.size() % 2 == 0 ? "CHAT WITH HER!" : "IGNORE HIM!");
}
