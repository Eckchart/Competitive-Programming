#include <iostream>
#include <unordered_map>
using namespace std;
unordered_map<char, unordered_map<char, char>> pos;


void precalc()
{
    const char line1[] = "qwertyuiop";
    const char line2[] = "asdfghjkl;";
    const char line3[] = "zxcvbnm,./";

    for (int i = 1; line1[i]; ++i)
    {
        pos['L'][line1[i]] = line1[i - 1];
    }
    for (int i = 0; line1[i + 1]; ++i)
    {
        pos['R'][line1[i]] = line1[i + 1];
    }

    for (int i = 1; line2[i]; ++i)
    {
        pos['L'][line2[i]] = line2[i - 1];
    }
    for (int i = 0; line2[i + 1]; ++i)
    {
        pos['R'][line2[i]] = line2[i + 1];
    }

    for (int i = 1; line3[i]; ++i)
    {
        pos['L'][line3[i]] = line3[i - 1];
    }
    for (int i = 0; line3[i + 1]; ++i)
    {
        pos['R'][line3[i]] = line3[i + 1];
    }
}


int main()
{
    precalc();
    ios::sync_with_stdio(0);
    cin.tie(0);

    char shift, seq[100];
    cin >> shift >> seq;
    const char &new_shift = shift == 'L' ? 'R' : 'L';

    for (int i = 0; seq[i]; ++i)
    {
        cout << pos[new_shift][seq[i]];
    }
}