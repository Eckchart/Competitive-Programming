#include <iostream>
#include <string>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    string coeffs_line, x_line;
    while (getline(cin, coeffs_line) && getline(cin, x_line))
    {
        coeffs_line += " ";
        int coeffs_size = coeffs_line.size();
        vector<int> coeffs;
        int nr_coeffs = 0;
        int i;
        for (i = 0; i < coeffs_size && coeffs_line[i] == ' '; ++i)
            ;
        for (; i < coeffs_size; ++i)
        {
            static string nr;
            switch (coeffs_line[i])
            {
            case ' ':
                coeffs.emplace_back(stoi(nr));
                ++nr_coeffs;
                nr = "";
                for (; i < coeffs_size && coeffs_line[i + 1] == ' '; ++i)
                    ;
                break;
            
            default:
                nr += coeffs_line[i];
            }
        }

        x_line += " ";
        int len = x_line.size();
        for (int i = 0; i < len; ++i)
        {
            static string cur_x;
            switch (x_line[i])
            {
            case ' ':
            {
                LL res = coeffs[0];
                int x = stoi(cur_x);
                for (int j = 1; j < nr_coeffs; ++j)
                {
                    // Something called Horner's method/algorithm/scheme.
                    res = res * x + coeffs[j];
                }
                cout << res;
                if (i != len - 1)
                {
                    cout << " ";
                }

                cur_x = "";
                break;
            }

            default:
                cur_x += x_line[i];
            }
        }

        cout << "\n";
    }
}
