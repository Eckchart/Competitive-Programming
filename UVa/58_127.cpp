#include <iostream>
#include <vector>
#include <stack>
#include <sstream>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int NR_PACK_CARDS = 52;


inline bool comp(const int pos1, const int pos2, const vector<stack<string>> &pack)
{
    return pack[pos1].top().front() == pack[pos2].top().front()
           || pack[pos1].top().back() == pack[pos2].top().back();
}


int main()
{
    cin.sync_with_stdio(0);

    string cur_line;
    while (getline(cin, cur_line) && cur_line.front() != '#')
    {
        istringstream line_stream(cur_line);
        string cur_card;
        vector<stack<string>> pack(NR_PACK_CARDS);
        for (int i = 0, last_card_pos = -1; ; ++i)
        {
            while (line_stream >> cur_card)
            {
                pack[++last_card_pos].emplace(cur_card);
            }
            if (i == 1)
            {
                break;
            }

            getline(cin, cur_line);
            // These two can be in either order, btw.
            line_stream.clear(), line_stream.str(cur_line);
        }

        int cur_size = 52;
        for (int pos = 0; pos < cur_size; ++pos)
        {
            int left1 = pos - 1, left3 = pos - 3;

            // Choose third card to the left, provided it is possible and
            // that it respects the given condition regarding the rank/suit
            // thing.
            if (left3 >= 0 && comp(left3, pos, pack))
            {
                pack[left3].emplace(pack[pos].top());
                pack[pos].pop();
                if (pack[pos].empty())
                {
                    pack.erase(begin(pack) + pos, begin(pack) + pos + 1);
                    --cur_size;
                }

                // The left-most position for which it is *POSSIBLE* (but not certain)
                // that another move has been made possible, after moving the card at
                // the top of the pile with the index 'pos' to the top of the pile with
                // the index 'left3' is, quite obviously, 'left3'; we do 'pos -= 4' instead
                // of 'pos -= 3' because 'pos' gets incremented (by 1) at the end of the
                // loop, and so in the end, at the beginning of the next iteration, 'pos'
                // will have been decremented by 3 correspondingly, which is what we wanted.
                // *EXACTLY THE SAME THING OCCURS FOR THE CASE WHEN WE MOVE THE CARD AT THE TOP
                // OF THE PILE WITH THE INDEX 'pos' TO THE TOP OF THE PILE WITH THE INDEX 'left3'.*
                pos -= 4;
            }

            // Choose first card to the left, provided it is possible and
            // that it respects the given condition regarding the rank/suit
            // thing.
            else if (left1 >= 0 && comp(left1, pos, pack))
            {
                pack[left1].emplace(pack[pos].top());
                pack[pos].pop();
                if (pack[pos].empty())
                {
                    pack.erase(begin(pack) + pos, begin(pack) + pos + 1);
                    --cur_size;
                }
                pos -= 2;
            }
        }

        const int &nr_piles = cur_size;
        cout << nr_piles << " " << (nr_piles == 1 ? "pile remaining:" : "piles remaining:");
        for (int i = 0; i < nr_piles; ++i)
        {
            cout << " " << pack[i].size();
        }
        cout << "\n";
    }
}
