#include <iostream>
#include <unordered_map>
using namespace std;
unordered_map<char, bool> letter_occurs;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    char str[100];
    int n;
    cin >> n >> str;

    for (int i = 0; str[i]; ++i)
    {
        letter_occurs[str[i]] = 1;
    }
    for (char chr = 'a'; chr <= 'z'; ++chr)
    {
        if (!letter_occurs[chr] && !letter_occurs[chr - 32])
        {
            cout << "NO";
            return 0;
        }
    }
    cout << "YES";
}