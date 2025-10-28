#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;


vector<string> split_string(string);  // *NOT* declared by me (it was in the template of the site).


//////////////////////////////////////////////////////////////////////////////////
// functions declared by me here

inline int sq(const int a)
{
    return a * a;
}


inline pld create_vector(const pld p1, const pld p2)
{
    return {p1.first - p2.first, p1.second - p2.second};
}


inline LD dot_product(const pld vector1, const pld vector2)
{
    return vector1.first * vector2.first + vector1.second * vector2.second;
}


// Also returns true if the point lies exactly *on* the boundary of the circle.
inline bool lies_in_circle(const pii point, const pii circle, const int r)
{
    return sq(point.first - circle.first) + sq(point.second - circle.second) <= sq(r);
}


// Also returns true if the point lies exactly *on* a side of the square.
inline bool lies_in_square(const pii point_vec, const pld vec1, const pld vec2)
{
    // Source: https://math.stackexchange.com/questions/2157931.
    const LD dp1 = dot_product(vec1, vec1), dp2 = dot_product(vec2, vec2),
             dp3 = dot_product(point_vec, vec1), dp4 = dot_product(point_vec, vec2);
    return 0 <= dp3 && dp3 <= dp1 && 0 <= dp4 && dp4 <= dp2;
}

//////////////////////////////////////////////////////////////////////////////////


int main()
{
    string wh_temp;
    getline(cin, wh_temp);

    vector<string> wh = split_string(wh_temp);

    int w = stoi(wh[0]);

    int h = stoi(wh[1]);

    string circleXCircleY_temp;
    getline(cin, circleXCircleY_temp);

    vector<string> circleXCircleY = split_string(circleXCircleY_temp);

    int circleX = stoi(circleXCircleY[0]);

    int circleY = stoi(circleXCircleY[1]);

    int r = stoi(circleXCircleY[2]);

    string x1Y1X3Y3_temp;
    getline(cin, x1Y1X3Y3_temp);

    vector<string> x1Y1X3Y3 = split_string(x1Y1X3Y3_temp);

    int x1 = stoi(x1Y1X3Y3[0]);

    int y1 = stoi(x1Y1X3Y3[1]);

    int x3 = stoi(x1Y1X3Y3[2]);

    int y3 = stoi(x1Y1X3Y3[3]);

    //////////////////////////////////////////////////////////////////////////////////
    // My solution begins here
    vector<string> canvas(h, string(w, '.'));

    const pld center_point = {(x1 + x3) / 2.0, (y1 + y3) / 2.0};
    const pld half_diag = {(x1 - x3) / 2.0, (y1 - y3) / 2.0};
    const pld corner2 = {center_point.first - half_diag.second, center_point.second + half_diag.first};
    const pld corner4 = {center_point.first + half_diag.second, center_point.second - half_diag.first};
    const pld vec1 = create_vector({x1, y1}, corner2);
    const pld vec2 = create_vector({x1, y1}, corner4);

    for (int line = 0; line < h; ++line)
    {
        for (int col = 0; col < w; ++col)
        {
            const pii point_vec = create_vector({x1, y1}, {col, line});
            if (lies_in_circle({col, line}, {circleX, circleY}, r) || lies_in_square(point_vec, vec1, vec2))
            {
                canvas[line][col] = '#';
            }
        }
    }

    for (const string &str : canvas)
    {
        cout << str << "\n";
    }

    //////////////////////////////////////////////////////////////////////////////////
}


vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y && x == ' ';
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
