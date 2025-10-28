#include <iostream>
#include <vector>
using namespace std;
using pdd = pair<double, double>;
vector<pair<pdd, pdd>> rect;


inline bool is_in_rect(const double &x, const double &y,
                       const double &x1, const double &y1, const double &x2, const double &y2)
{
    return x1 < x && x < x2 && y2 < y && y < y1;
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    char type;
    double x1, y1, x2, y2;

    cin >> type;
    while (type != '*')
    {
        cin >> x1 >> y1 >> x2 >> y2;
        rect.push_back({{x1, y1}, {x2, y2}});
        cin >> type;
    }

    short ind2 = 1;
    bool ok = false;
    short len = rect.size();
    double x, y;
    cin >> x >> y;
    while (x != 9999.9 && y != 9999.9)
    {
        for (short i = 0; i < len; ++i)
        {
            if (is_in_rect(x, y, rect[i].first.first, rect[i].first.second,
                           rect[i].second.first, rect[i].second.second))
            {
                cout << "Point " << ind2 << " is contained in figure " << i + 1 << "\n";
                ok = true;
            }
        }

        if (!ok)
        {
            cout << "Point " << ind2 << " is not contained in any figure\n";
        }
        ok = false;
        ++ind2;
        cin >> x >> y;
    }
}