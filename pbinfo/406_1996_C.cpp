#include <string>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    ifstream cin("zigzag.in");
    ofstream cout("zigzag.out");

    int nr_lines, len;
    cin >> nr_lines >> len;
    cin.ignore();
    string enc_message;
    getline(cin, enc_message);

    string res(len, '?');
    for (int cur_line = 0; cur_line < nr_lines; ++cur_line)
    {
        static int enc_mess_pos = 0;
        int res_pos = cur_line;

        if (cur_line == 0 || cur_line == nr_lines - 1)
        {
            while (res_pos < len)
            {
                res[res_pos] = enc_message[enc_mess_pos++];
                res_pos += 2 * (nr_lines - 1);
            }
        }
        else
        {
            bool alternate = 0;
            while (res_pos < len)
            {
                res[res_pos] = enc_message[enc_mess_pos++];
                if (alternate)
                {
                    res_pos += 2 * cur_line;
                }
                else
                {
                    res_pos += 2 * (nr_lines - cur_line - 1);
                }
                alternate ^= 1;
            }
        }
    }

    cout << res;
}
