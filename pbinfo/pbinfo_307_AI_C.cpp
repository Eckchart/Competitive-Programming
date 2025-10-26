#include <fstream>
#include <algorithm>
#include <queue>
#include <utility>
#include <cstring>
#include <climits>
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
const US nr_dirs = 4;
const short dx[] = {-1, 0, 1, 0},
            dy[] = {0, 1, 0, -1};
/* 1 <= n <= 1.000;
 * 1 <= k <= 150.000.
 */
US n, T1, T2, S1, S2, S3, S4, R1, R2, R3, R4;
UL k;
// min1_R1 -> first robot, first laser
// min1_R2 -> first robot, second laser
// min2_R1 -> second robot, first laser
// min2_R2 -> second robot, second laser
/* you might get a case where e.g. min1_R1 = 0, min2_R2 = 0, min1_R2 = 20, min2_R1 = 19,
 * in which case, at the end, we'll basically display 0 - 1, which, because the
 * variables are of an unsigned type, will be something like 4294967295, so if a robot
 * couldn't protect the target from one of the sources, it's better if those variables
 * are the highest possible value of their type, instead of the lowest...
 */
UL min1_R1 = ULONG_MAX, min1_R2 = ULONG_MAX,
   min2_R1 = ULONG_MAX, min2_R2 = ULONG_MAX;
L A[1002][1002], B[1002][1002];
std::queue<std::pair<US, US>> Q;


/**
 * @param x1: x coordinate of the laser.
 * @param y1: y coordinate of the laser.
 * @param x2: x coordinate of the robot.
 * @param y2: y coordinate of the robot.
 * @param x3: x coordinate of the target.
 * @param y3: y coordinate of the target.
 */
inline bool is_between_points(US x1, US y1, US x2, US y2, US x3 = T1, US y3 = T2)
{
    // this works fine, except for the case where the
    // coordinates of the robot are equal to the coordinates
    // of the target (of which we take care elsewhere).
    return x2 >= std::min(x1, x3) && x2 <= std::max(x1, x3) &&
           y2 >= std::min(y1, y3) && y2 <= std::max(y1, y3);
}


/**
 * @brief: checks if 3 points are collinear;
 * See: https://www.geeksforgeeks.org/program-check-three-points-collinear/;
 * @param x1: x coordinate of the laser.
 * @param y1: y coordinate of the laser.
 * @param x2: x coordinate of the robot.
 * @param y2: y coordinate of the robot.
 * @param x3: x coordinate of the target.
 * @param y3: y coordinate of the target.
 */
bool are_collinear(L x1, L y1, L x2, L y2, L x3 = T1, L y3 = T2)
{
    // Note: y3 - y2 can be negative, so we need the variables
    // to be of a signed type (that type should be prety much 'long',
    // because, hypothetically, I guess we could have something like
    // y3 = 1000, y2 = 1, x2 = 1000, x1 = 1, and then the product of
    // (y3 - y2) * (x2 - x1) would be 998.001, which would greatly
    // exceed 'short' type's limit).
    return (y3 - y2) * (x2 - x1) == (y2 - y1) * (x3 - x2) &&
           is_between_points(x1, y1, x2, y2, x3, y3);
}


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[0][i] = A[i][n + 1] = A[n + 1][i] = -1;
    }
}


void Lee(US& a, US& b, bool robot)
{
    Q.push({a, b});
    A[a][b] = 1;

    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();

        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] == 0)
            {
                A[new_line][new_col] = A[pos.first][pos.second] + 1;
                Q.push({new_line, new_col});

                // "first" laser
                if (are_collinear(S1, S2, new_line, new_col))
                {
                    if (robot == 0 && min1_R1 == ULONG_MAX)
                    {
                        min1_R1 = A[new_line][new_col];
                    }
                    else if (robot == 1 && min2_R1 == ULONG_MAX)
                    {
                        min2_R1 = A[new_line][new_col];
                    }
                }
                // "second" laser
                if (are_collinear(S3, S4, new_line, new_col))
                {
                    if (robot == 0 && min1_R2 == ULONG_MAX)
                    {
                        min1_R2 = A[new_line][new_col];
                    }
                    else if (robot == 1 && min2_R2 == ULONG_MAX)
                    {
                        min2_R2 = A[new_line][new_col];
                    }
                }
            }
        }
    }
}


UL first_ex()
{
    UL len_longest_wall = 0;
    UL cur_len_wall = 0;

    // line by line
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= n; ++j)
        {
            if (A[i][j] == -1)
            {
                ++cur_len_wall;
            }
            else
            {
                len_longest_wall = std::max(len_longest_wall, cur_len_wall);
                cur_len_wall = 0;
            }
        }
        len_longest_wall = std::max(len_longest_wall, cur_len_wall);
        cur_len_wall = 0;
    }

    cur_len_wall = 0;
    // column by column
    for (US j = 1; j <= n; ++j)
    {
        for (US i = 1; i <= n; ++i)
        {
            if (A[i][j] == -1)
            {
                ++cur_len_wall;
            }
            else
            {
                len_longest_wall = std::max(len_longest_wall, cur_len_wall);
                cur_len_wall = 0;
            }
        }
        len_longest_wall = std::max(len_longest_wall, cur_len_wall);
        cur_len_wall = 0;
    }
    return len_longest_wall;
}


int main()
{
    std::ifstream fisierIN("ai.in");
    fisierIN >> n;
    border();
    fisierIN >> T1 >> T2 >> S1 >> S2 >> S3 >> S4 >> R1 >> R2 >> R3 >> R4;
    fisierIN >> k;
    for (UL i = 0, x, y; i < k; ++i)
    {
        fisierIN >> x >> y;
        A[x][y] = -1;
    }
    // B = A.
    memcpy(B, A, sizeof A);

    A[T1][T2] = -1;

    std::ofstream fisierOUT("ai.out");

    fisierOUT << first_ex() << "\n";

    Lee(R1, R2, 0);

    // A = B, i.e. resetting A.
    memcpy(A, B, sizeof B);

    Lee(R3, R4, 1);

    fisierOUT << std::min(std::max(min1_R1, min2_R2), std::max(min1_R2, min2_R1)) - 1;
}


// ID: #1066.