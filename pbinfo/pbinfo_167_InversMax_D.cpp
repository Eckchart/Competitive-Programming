#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>
using namespace std;


bool contains_letter(string a)
{
    return any_of(begin(a), end(a), ::isalpha);
}


int main()
{
    cin.sync_with_stdio(0);
    
    string input;
    getline(cin, input);
    
    istringstream line_stream(input);
    string str;
    vector<string> strs;
    int max_len = 0, nr_strs = 0;
    while (line_stream >> str)
    {
        if (contains_letter(str))
        {
            max_len = max(max_len, (int)str.size());
        }

        strs.emplace_back(str);
        ++nr_strs;
    }

    vector<int> nr_spaces(nr_strs);
    int i = 0, len_in = input.size();
    for (int &nr_cur_space : nr_spaces)
    {
        while (i < len_in && isspace(input[i]))
        {
            ++i;
            ++nr_cur_space;
        }
        for (; i < len_in && !isspace(input[i]); ++i)
            ;
    }
    
    for (int i = 0; i < nr_strs; ++i)
    {
        if (strs[i].size() == max_len && contains_letter(strs[i]))
        {
            reverse(begin(strs[i]), end(strs[i]));
        }

        cout << setw(nr_spaces[i]) << "" << strs[i];
    }
}

// Note: Whole problem (mostly) was about the fact that you could have spaces before
// the first word/string (and also that you could have a variable amount of spaces
// between words, i.e. not just 1 space separating them (however, that seems to not
// matter at all, and so you can output just 1 space between words and it'd get AC
// for that test anyway; I guess then that the problem was that even if there were
// some number of spaces before the first string/word, you still needed to output
// 1 space or so before the first word, which I wasn't doing; anyway this current
// solution seems much more correct to me than any other variants)).


// ID: #2681.