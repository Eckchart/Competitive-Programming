#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


inline ll sq(const int a)
{
    return a * a;
}


// This can actually overflow 'int' (thus, we cast it to a 'long long') if, say, the home point
// of some mole is exactly the point {-10^4, -10^4}, and we *have* to rotate the mole's position
// around that point in the optimal solution, the new point thus having coordinates bigger in the
// absolute value than 10^4 (e.g. {-10^5, -10^5}).
inline ll sq_dist(const pi &p1, const pi &p2)
{
    return sq(p1.first - p2.first) + sq(p1.second - p2.second);
}


/**
 * Rotates point @param pnt about/around point @param home *counter-clockwise* by
 * 90 degrees / pi / 2 radians.
 * Source: https://math.stackexchange.com/questions/2138328 (*DEFINITELY* understand
 * *why* it's like that, and *why* it's correct, and *how* it works, etc...).
 * Later Edit: Yeah I've 100% understood why and how it works, but I'm kinda too lazy
 * to explain it here and stuff, but I reckon that if I got it once (completely by myself),
 * I'll get it as many times as needed from now on.
 */
void rotate_cc(pi &pnt, const pi &home)
{
    pnt = {home.first + home.second - pnt.second, pnt.first + home.second - home.first};
}


vector<array<pi, 4>> pos_sqs;
int min_nr_ops = 13;
void find_sqs(const int idx, const int cur_nr_ops, array<pi, 4> &init_poss, const array<pi, 4> &home_poss)
{
    static array<pi, 4> cur_new_poss;
    
    if (idx == 4)
    {
        // First, make sure we won't add a square which is in fact just a point.
        bool is_point{false};
        for (int i = 0; i < 4 && !is_point; ++i)
        {
            for (int j = i + 1; j < 4 && !is_point; ++j)
            {
                if (sq_dist(cur_new_poss[i], cur_new_poss[j]) == 0)
                {
                    is_point = true;
                }
            }
        }
        if (is_point)
        {
            return;
        }

        // What I'm doing here is that I'm first finding two opposite points (in this case, I pick point 0 and find its opposite point),
        // and then seeing if the current 4 points form a square by checking if 2 consecutive (i.e. non-parallel) sides are equal, and
        // if the diagonals are equal as well (first condition is the consecutive sides check, second condition is the diagonals check).
        // If the sides we checked weren't consecutive, then it would return true in the case that the 4 points form a rectangle, as well.
        // If we didn't check for the diagonals being equal, it would return true in the case that the 4 points form a rhombus (which is
        // wrong because in a square, the angle between any 2 sides is 90 degrees, which is *NOT* the case in a rhombus).
        if (sq_dist(cur_new_poss[0], cur_new_poss[1]) > sq_dist(cur_new_poss[0], cur_new_poss[2]))  // pnt[1] is opposite of pnt[0]
        {
            if (sq_dist(cur_new_poss[0], cur_new_poss[2]) == sq_dist(cur_new_poss[2], cur_new_poss[1])
                && sq_dist(cur_new_poss[0], cur_new_poss[1]) == sq_dist(cur_new_poss[2], cur_new_poss[3]))
            {
                min_nr_ops = min(min_nr_ops, cur_nr_ops);
            }
        }
        else if (sq_dist(cur_new_poss[0], cur_new_poss[2]) > sq_dist(cur_new_poss[0], cur_new_poss[1]))  // pnt[2] is opposite of pnt[0]
        {
            if (sq_dist(cur_new_poss[0], cur_new_poss[1]) == sq_dist(cur_new_poss[1], cur_new_poss[2])
                && sq_dist(cur_new_poss[0], cur_new_poss[2]) == sq_dist(cur_new_poss[1], cur_new_poss[3]))
            {
                min_nr_ops = min(min_nr_ops, cur_nr_ops);
            }
        }
        // pnt[3] is opposite of pnt[0]
        else if (sq_dist(cur_new_poss[0], cur_new_poss[1]) == sq_dist(cur_new_poss[1], cur_new_poss[3])
                && sq_dist(cur_new_poss[0], cur_new_poss[3]) == sq_dist(cur_new_poss[1], cur_new_poss[2]))
        {
            min_nr_ops = min(min_nr_ops, cur_nr_ops);
        }

        return;
    }

    for (int i = 0; i < 4; ++i)
    {
        cur_new_poss[idx] = init_poss[idx];
        find_sqs(idx + 1, cur_nr_ops + i, init_poss, home_poss);
        rotate_cc(init_poss[idx], home_poss[idx]);
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    while (n--)
    {
        array<pi, 4> init_poss, home_poss;
        for (int i = 0; i < 4; ++i)
        {
            int x, y, hx, hy;
            cin >> x >> y >> hx >> hy;

            init_poss[i] = {x, y};
            home_poss[i] = {hx, hy};
        }

        find_sqs(0, 0, init_poss, home_poss);

        cout << (min_nr_ops == 13 ? -1 : min_nr_ops) << "\n";

        min_nr_ops = 13;
    }
}