#include <fstream>
#include <algorithm>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


string operator*(const string &str, const int &times)
{
    string res_str;
    for (int i = 0; i < times; ++i)
    {
        res_str += str;
    }
    return res_str;
}


// Returns 1 if a <= b, else 0.
bool comp(const string &a, const int &len_a, const string &b, const int &len_b)
{
    for (int i = 0; i < len_b; ++i)
    {
        if (b[i] != a[i % len_a])
        {
            return a[i % len_a] < b[i];
        }
    }

    return 1;
}


int main()
{
    ifstream fin("periodic.in");

    int L;
    fin >> L;
    string A;
    fin >> A;
    int len = A.size();

    ofstream fout("periodic.out");

    if (L > len)
    {
        string ans(L - 1, '0');
        fout << "1" + ans;
    }
    else if (len % L != 0)
    {
        string ans(L - 1, '0');
        fout << ("1"  + ans) * (len / L + 1);
    }
    else
    {
        if (count(begin(A), end(A), '9') == len)
        {
            string ans(L - 1, '0');
            fout << ("1" + ans) * (len / L + 1);
        }
        else
        {
            string res(L, '?');

            for (int i = L - 1; ~i; --i)
            {
                res[i] = A[i];
            }

            if (comp(res, L, A, len))
            {
                int i;
                for (i = L - 1; ~i && A[i] == '9'; --i)
                {
                    res[i] = '0';
                }
                res[i] = A[i] + 1;
            }

            fout << res * (len / L);
        }
    }
}
