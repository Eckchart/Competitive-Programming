#include <iostream>
#include <string>
using namespace std;
string orig_a, orig_b;
int transf_a, transf_b, transf_c;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> orig_a >> orig_b;
    for (short i = 0; i < orig_a.size(); ++i)
    {
        if (orig_a[i] != '0')
        {
            transf_a = transf_a * 10 + orig_a[i] - '0';
        }
    }

    for (short i = 0; i < orig_b.size(); ++i)
    {
        if (orig_b[i] != '0')
        {
            transf_b = transf_b * 10 + orig_b[i] - '0';
        }
    }

    string orig_c = to_string(stoi(orig_a) + stoi(orig_b));

    for (short i = 0; i < orig_c.size(); ++i)
    {
        if (orig_c[i] != '0')
        {
            transf_c = transf_c * 10 + orig_c[i] - '0';
        }
    }

    cout << (transf_a + transf_b == transf_c ? "YES" : "NO");
}