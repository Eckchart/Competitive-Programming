#include <iostream>
#include <string>
#include <string.h>
#include <unordered_set>
using namespace std;
unordered_set<char> distinct_letters;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string str;
    getline(cin, str);

    for (const char chr : str)
    {
        if (isalpha(chr))
        {
            distinct_letters.insert(chr);
        }
    }

    cout << distinct_letters.size();
}