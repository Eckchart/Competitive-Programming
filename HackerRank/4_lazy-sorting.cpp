#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


// *NOT* declared by me (it was in the template of the site).
vector<string> split_string(string);


// My solution is contained in this function.
double solve(vector<int> P)
{
    if (is_sorted(begin(P), end(P)))
    {
        return 0;
    }
    
    // HackerRank's compiler (with its compilation options) throws an error if 'P.size()' is
    // implicitly narrowed into an 'int' (from an 'unsigned int')...
    const int nr_elems{(int)P.size()};
    ll fact[19]{1};
    for (int i = 1; i <= nr_elems; ++i)
    {
        fact[i] = fact[i - 1] * i;
    }
    int occ[101]{};
    for (const int nr : P)
    {
        ++occ[nr];
    }

    ll res{fact[nr_elems]};
    for (int nr = 1; nr <= 100; ++nr)
    {
        res /= fact[occ[nr]];
    }

    return res;
}


int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int P_count;
    cin >> P_count;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string P_temp_temp;
    getline(cin, P_temp_temp);

    vector<string> P_temp = split_string(P_temp_temp);

    vector<int> P(P_count);

    for (int i = 0; i < P_count; i++) {
        int P_item = stoi(P_temp[i]);

        P[i] = P_item;
    }

    double result = solve(P);

    // Though it said my solution should only be the code in the 'solve' function, I can't find another
    // way to solve the precision problem than this...
    fout << setprecision(6) << fixed << result << "\n";

    fout.close();

    return 0;
}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
