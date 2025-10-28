#include <iostream>
#include <algorithm>
using namespace std;
using CSAMP = const short&;


inline bool do_overlap(CSAMP x1, CSAMP y1, CSAMP x2, CSAMP y2,
                       CSAMP _x1, CSAMP _y1, CSAMP _x2, CSAMP _y2)
{
    // Is to the right of the other.
    if (x1 >= _x2 || _x1 >= x2)
    {
        return false;
    }
    // Is above the other.
    if (y1 >= _y2 || _y1 >= y2)
    {
        return false;
    }

    // None, thus they overlap.
    return true;
}


int main()
{
    short t, cnt = 0;
    short x1, y1, x2, y2;
    short _x1, _y1, _x2, _y2;
    cin >> t;

    while (t--)
    {
        cin >> x1 >> y1 >> x2 >> y2;
        cin >> _x1 >> _y1 >> _x2 >> _y2;

        // You really just have to output it all like this...

        if (cnt++ > 0)
        {
            cout << "\n";
        }

        if (do_overlap(x1, y1, x2, y2, _x1, _y1, _x2, _y2))
        {
            pair<short, short> res_bot_left, res_top_right;
            res_bot_left.first = max(x1, _x1);
            res_top_right.first = min(x2, _x2);
            res_bot_left.second = max(y1, _y1);
            res_top_right.second = min(y2, _y2);

            cout << res_bot_left.first << " " << res_bot_left.second << " " <<
                    res_top_right.first << " " << res_top_right.second << "\n";
        }
        else
        {
            cout << "No Overlap\n";
        }
    }
}
