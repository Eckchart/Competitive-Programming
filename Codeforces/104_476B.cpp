#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;
short nr_q_marks, str_len, final_pos1;
vector<short> q_marks_pos;
double nr_favourable_cases;
string s2;


void solve(const short &index)
{
    if (index == nr_q_marks)
    {
        short cur_pos = 0;
        for (short i = 0; i < str_len; ++i)
        {
            cur_pos += 44 - s2[i];
        }

        nr_favourable_cases += cur_pos == final_pos1;
        
        return;
    }

    for (const char &move : {'+', '-'})
    {
        s2[q_marks_pos[index]] = move;
        solve(index + 1);
    }
}


int main()
{
    cin.sync_with_stdio(0);

    string s1;
    cin >> s1 >> s2;

    str_len = s1.size();

    short final_pos2 = 0;
    for (int i = 0; i < str_len; ++i)
    {
        if (s2[i] == '?')
        {
            ++nr_q_marks;
            q_marks_pos.emplace_back(i);
        }
        else
        {
            final_pos2 += 44 - s2[i];
        }
        
        final_pos1 += 44 - s1[i];
    }

    if (nr_q_marks == 0 && final_pos2 == final_pos1)
    {
        cout << setprecision(9) << fixed << 1.0;
        return 0;
    }

    solve(0);

    cout << setprecision(9) << fixed << nr_favourable_cases / (1 << nr_q_marks);
}