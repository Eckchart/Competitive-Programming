#include <iostream>
#include <string>
#include <cstring>
using namespace std;
int len1, len2;


// checks if s1 contains an anagram of s2.
bool is_anagram(const string &s1, const string &s2)
{
    int cnt1[150], cnt2[150];
    memset(cnt1, 0, sizeof cnt1);
    memset(cnt2, 0, sizeof cnt2);

    for (int i = 0; i < len1; ++i)
    {
        ++cnt1[s1[i]];
    }
    for (int i = 0; i < len2; ++i)
    {
        ++cnt2[s2[i]];
    }
    for (const char &chr : s2)
    {
        if (cnt1[chr] < cnt2[chr])
        {
            return false;
        }
    }
    return true;
}


int main()
{
    cin.sync_with_stdio(0);

    string s1, s2;
    cin >> s1 >> s2;
    len1 = s1.size(), len2 = s2.size();

    if (is_anagram(s1, s2))
    {
        if (len1 == len2)
        {
            cout << "array";
        }
        else
        {
            int j = 0;
            for (int i = 0; j < len2 && i < len1; ++i)
            {
                if (s1[i] == s2[j])
                {
                    ++j;
                }
            }
            if (j == len2)
            {
                cout << "automaton";
            }
            else
            {
                cout << "both";
            }
        }
    }
    else
    {
        cout << "need tree";
    }
}