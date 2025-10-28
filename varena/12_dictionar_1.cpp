#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;


int main()
{
    ifstream cin("dictionar.in");
    ofstream cout("dictionar.out");

    string cur_word;
    vector<string> words;
    bool found_last_word = false;
    int nr_words = 0;
    while (!found_last_word && cin >> cur_word)
    {
        if (cur_word.back() == '.')
        {
            cur_word = cur_word.substr(0, cur_word.size() - 1);
            found_last_word = true;
        }
        words.emplace_back(cur_word);
        ++nr_words;
    } 

    int N;
    cin >> N;

    unordered_map<string, string> dict;
    dict.reserve(4 * N);
    dict.max_load_factor(0.25);
    while (N--)
    {
        string martian, usual;
        cin >> martian >> usual;

        dict[martian] = usual;
    }

    cout << nr_words << "\n";
    for (int i = 0; i < nr_words - 1; ++i)
    {
        cout << dict[words[i]] + " ";
    }
    cout << dict[words.back()] + ".";
}
