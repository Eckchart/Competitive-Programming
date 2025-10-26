#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;


int main()
{
    ifstream cin("lungimerandmax.in");
    ofstream cout("lungimerandmax.out");

    int l;
    cin >> l;
    cin.ignore();

    vector<string> strs;
    string words, str;
    getline(cin, words);
    istringstream words_stream(words);
    while (words_stream >> str)
    {
        strs.emplace_back(str);
    }

    for (const string &str : strs)
    {
        int str_len = str.size();
        static int line_len = 0;

        if (line_len + str_len + 1 - !line_len <= l)
        {
            if (line_len)
            {
                cout << " ";
            }
            cout << str;
            line_len += str_len + 1 - !line_len;
        }
        else
        {
            cout << "\n" << str;
            line_len = str_len;
        }
    }
}
