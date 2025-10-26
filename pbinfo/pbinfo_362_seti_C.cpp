#include <fstream>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <string>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
char alphabet[10];
unordered_map<string, UL> occ;
unordered_map<char, US> alph_pos;
string word;
vector<string> words;


bool comp(string word1, string word2)
{
    for (US i = 0; i < 3; ++i)
    {
        if (word1[i] != word2[i])
        {
            return alph_pos[word1[i]] < alph_pos[word2[i]];
        }
    }
    return alph_pos[word1[3]] < alph_pos[word2[3]];
}


void precalc_alphabet()
{
    for (US pos = 0; pos < 10; ++pos)
    {
        alph_pos[alphabet[pos]] = pos;
    }
}


int main()
{
    // For some reason it doesn't work (gives TLE) if we use
    // words.resize(x), where x is any number > 1.
    // Maybe because unordered_map has O(n) worst case complexity,
    // which applies when we 'resize' it for every number between 1
    // and 1E4 (the value we would 'resize' it with)?
    words.reserve(1E4);
    occ.reserve(1E4);
    alph_pos.reserve(10);
    ifstream fin("seti.in");

    fin >> alphabet;
    precalc_alphabet();
    
    while (fin >> word)
    {
        if (occ[word] == 0)
        {
            words.emplace_back(word);
        }
        ++occ[word];
    }

    sort(begin(words), end(words), comp);

    ofstream fout("seti.out");
    for (const string &word : words)
    {
        while (occ[word]--)
        {
            fout << word << "\n";
        }
    }
}


// ID: #2416.
