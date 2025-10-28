#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("cerc3.in");
    ofstream cout("cerc3.out");

    int n;
    cin >> n;

    auto gcd = [](int a, int b) -> int
    {
        while (b)
        {
            const int aux = b;
            b = a % b;
            a = aux;
        }
        return a;
    };

    map<pi, vector<array<int, 3>>> circles_on_same_line;
    while (n--)
    {
        // [0] = x-coordinate;
        // [1] = y-coordinate;
        // [2] = radius.
        array<int, 3> circle;
        for (int i = 0; i < 3; ++i)
        {
            cin >> circle[i];
        }

        const int _gcd = gcd(circle[0], circle[1]);
        circles_on_same_line[{circle[1] / _gcd, circle[0] / _gcd}].push_back({circle[2], circle[0], circle[1]});
    }

    auto sq = [](const int a) -> int
    {
        return a * a;
    };

    auto sq_dist = [&sq](const int x1, const int y1, const int x2, const int y2) -> int
    {
        return sq(x1 - x2) + sq(y1 - y2);
    };

    auto are_ext = [&sq, &sq_dist](const array<int, 3> &circle1, const array<int, 3> &circle2) -> bool
    {
        return sq_dist(circle1[1], circle1[2], circle2[1], circle2[2]) > sq(circle1[0] + circle2[0]);
    };

    int q{}, p;
    for (auto &elem : circles_on_same_line)
    {
        auto &circles_on_cur_line = elem.second;
        sort(begin(circles_on_cur_line), end(circles_on_cur_line), [](const array<int, 3> &circle1, const array<int, 3> &circle2) -> bool
        {
            if (circle1[1] == circle2[1])
            {
                if (circle1[2] == circle2[2])
                {
                    return circle1[0] < circle2[0];
                }
                return circle1[2] > circle2[2];
            }
            return circle1[1] > circle2[1];
        });
        vector<array<int, 3>> cur_ext_circles;
        int cur_nr_ext_circles{};

        for (const auto &it_circle : circles_on_cur_line)
        {
            if (all_of(begin(cur_ext_circles), end(cur_ext_circles), [&](const array<int, 3> &ext_circle) -> bool { return are_ext(it_circle, ext_circle); }))
            {
                cur_ext_circles.emplace_back(it_circle);
                ++cur_nr_ext_circles;
            }
        }

        if (cur_nr_ext_circles > q)
        {
            q = cur_nr_ext_circles;
            p = 1;
        }
        else if (cur_nr_ext_circles == q)
        {
            ++p;
        }
    }

    cout << circles_on_same_line.size() << " " << q << " " << p;
}
