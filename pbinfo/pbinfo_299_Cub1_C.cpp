#include <fstream>
#include <queue>
#include <tuple>
#include <vector>
#include <stack>
using US = unsigned short;
using UL = unsigned long;
const US nr_dirs = 6;
const short dx[] = {1, -1, 0, 0,  0,  0},
            dy[] = {0,  0, 1, 0, -1,  0},
            dz[] = {0,  0, 0, 1,  0, -1};
/* p = 1, 2;
 * 1 <= n <= 100;
 * 0 <= element of 3d array <= 63.
 */
US p, n;
US A[102][102][102];
// Not hard to see we need UL for what we're
// doing with this 3d array.
UL B[102][102][102];
bool C[102][102][102];
const std::tuple<US, US, US> beg = std::make_tuple(1, 1, 1);
std::queue<std::tuple<US, US, US>> Q;
std::stack<std::tuple<US, US, US>> path;


/**
 * @param nr: the number to check;
 * @param bit: the position of the bit to check (the zeroth bit
 * is the right-most, and they range from 0 to 5 (inclusive),
 * for this problem).
 */
inline bool is_set_bit(const US &nr, const US &bit)
{
    return nr & (1 << bit);
}   


// Checks if a position is in the cube (positions begin from
// (1, 1, 1) and end at (n, n, n)).
inline bool is_in_cube(const std::tuple<US, US, US> &t)
{
    return std::get<0>(t) >= 1 && std::get<1>(t) >= 1 && std::get<2>(t) >= 1 &&
           std::get<0>(t) <= n && std::get<1>(t) <= n && std::get<2>(t) <= n;
}


bool is_neighbours(const std::tuple<US, US, US> &t1, const std::tuple<US, US, US> &t2)
{
    std::tuple<US, US, US> new_pos;
    for (US i = 0; i < nr_dirs; ++i)
    {
        std::get<0>(new_pos) = std::get<0>(t1) + dx[i];
        std::get<1>(new_pos) = std::get<1>(t1) + dy[i];
        std::get<2>(new_pos) = std::get<2>(t1) + dz[i];

        // We don't really need to check that the positions be in the cube,
        // since that's in fact not really what this function does (or should do)
        // (i.e., from its name also, it should just check if two positions
        // are neighbours, not anything else, and two positions can be neighbours
        // even if they're beyond the given bounds). We have code elsewhere to
        // check that kind of stuff.
        if (new_pos == t2 && is_set_bit(A[std::get<0>(t1)][std::get<1>(t1)][std::get<2>(t1)], i))
        {
            return true;
        }
    }
    return false;
}


// (nr_accessible_chambers)
US nr_acc_chambers(const std::tuple<US, US, US> &t)
{
    US acc_chambers = 0;
    std::tuple<US, US, US> new_pos;
    for (US i = 0; i < nr_dirs; ++i)
    {
        std::get<0>(new_pos) = std::get<0>(t) + dx[i];
        std::get<1>(new_pos) = std::get<1>(t) + dy[i];
        std::get<2>(new_pos) = std::get<2>(t) + dz[i];

        if (is_set_bit(A[std::get<0>(t)][std::get<1>(t)][std::get<2>(t)], i)
            && is_in_cube(new_pos))
        {
            ++acc_chambers;
        }
    }
    return acc_chambers;
}


// Lee for 3d, pretty much.
void Lee()
{
    Q.push(beg);
    C[1][1][1] = 1;

    while (!Q.empty())
    {
        const auto pos = Q.front();
        Q.pop();

        std::tuple<US, US, US> new_pos;
        for (US i = 0; i < nr_dirs; ++i)
        {
            std::get<0>(new_pos) = std::get<0>(pos) + dx[i];
            std::get<1>(new_pos) = std::get<1>(pos) + dy[i];
            std::get<2>(new_pos) = std::get<2>(pos) + dz[i];

            if (is_in_cube(new_pos) &&
                is_set_bit(A[std::get<0>(pos)][std::get<1>(pos)][std::get<2>(pos)], i) &&
                C[std::get<0>(new_pos)][std::get<1>(new_pos)][std::get<2>(new_pos)] == 0)
            {
                B[std::get<0>(new_pos)][std::get<1>(new_pos)][std::get<2>(new_pos)] = B[std::get<0>(pos)][std::get<1>(pos)][std::get<2>(pos)] + 1;
                C[std::get<0>(new_pos)][std::get<1>(new_pos)][std::get<2>(new_pos)] = 1;
                Q.push(new_pos);
            }
        }
    }
}


void Retrace()
{
    UL last_val = B[n][n][n];
    std::tuple<US, US, US> good_coords;
    Q.push(std::make_tuple(n, n, n));
    path.push(std::make_tuple(n, n, n));

    while (true)
    {
        const auto pos = Q.front();
        Q.pop();

        std::tuple<US, US, US> new_pos;
        for (US i = 0; i < nr_dirs; ++i)
        {
            std::get<0>(new_pos) = std::get<0>(pos) + dx[i];
            std::get<1>(new_pos) = std::get<1>(pos) + dy[i];
            std::get<2>(new_pos) = std::get<2>(pos) + dz[i];

            if (is_neighbours(new_pos, pos))
            {
                // First condition checks that the position was actually visited at all,
                // although it is pretty redundant, but to make it all work, you'd need to
                // remove it + either make the 'else if' into a simple 'if', either put the
                // 'else if' first (i.e. as an 'if') and this 'if' after, as an 'else if'.
                // If you simply remove the first condition, well, you can see what happens
                // with the input given by the example in fact.
                if (B[std::get<0>(new_pos)][std::get<1>(new_pos)][std::get<2>(new_pos)]
                    && B[std::get<0>(new_pos)][std::get<1>(new_pos)][std::get<2>(new_pos)] == last_val - 1)
                {
                    good_coords = new_pos;
                }
                else if (new_pos == beg)
                {
                    path.emplace(beg);
                    return;
                }
            }
        }
        Q.push(good_coords);
        path.emplace(good_coords);
        --last_val;
    }
}


int main()
{
    std::ifstream fisierIN("cub1.in");

    fisierIN >> p >> n;

    if (p == 1)
    {
        US cur_nr_chambers, max_nr_chambers = 0;
        std::tuple<US, US, US> final_pos;

        for (US i = 1; i <= n; ++i)
        {
            for (US j = 1; j <= n; ++j)
            {
                for (US k = 1; k <= n; ++k)
                {
                    fisierIN >> A[i][j][k];
                    cur_nr_chambers = nr_acc_chambers(std::make_tuple(i, j, k));
                    if (cur_nr_chambers > max_nr_chambers)
                    {
                        max_nr_chambers = cur_nr_chambers;
                        final_pos = std::make_tuple(i, j, k);
                    }
                }
            }
        }

        std::ofstream fisierOUT("cub1.out");
        fisierOUT << std::get<0>(final_pos) << " " << std::get<1>(final_pos) << " " << std::get<2>(final_pos);
    }
    else
    {
        for (US i = 1; i <= n; ++i)
        {
            for (US j = 1; j <= n; ++j)
            {
                for (US k = 1; k <= n; ++k)
                {
                    fisierIN >> A[i][j][k];
                }
            }
        }

        Lee();

        if (B[n][n][n] == 0)
        {
            std::ofstream fisierOUT("cub1.out");
            fisierOUT << -1;
            return 0;
        }

        Retrace();

        std::ofstream fisierOUT("cub1.out");

        fisierOUT << ++B[n][n][n] << "\n";
        while (!path.empty())
        {
            const auto cur_elem = path.top();
            fisierOUT << std::get<0>(cur_elem) << " " << std::get<1>(cur_elem) << " " << std::get<2>(cur_elem) << "\n";
            path.pop();
        }
    }
}


// ID: #628.
