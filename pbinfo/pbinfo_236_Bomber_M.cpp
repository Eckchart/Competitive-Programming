#include <fstream>
typedef short S;
typedef unsigned short US;
/* 1 <= n <= 100;
 * 1 <= I <= n;
 * -200 <= x, y <= 200;
 * 1 <= p <= 30.
 */
US n, I, p;
S x, y;
US nr_detonated_bombs = 0;
bool is_detonated[100];


struct Bomb
{
    S line, col;
    US pow;
} atts[100];


/**
 * @brief: checks if a point with coords (xp, yp) is inside or ON a circle.
 * (See: https://math.stackexchange.com/questions/198764.)
 * @param xc: x coordinate of the CENTER of the circle.
 * @param yc: y coordinate of the CENTER of the circle.
 * @param xp: x coordinate of the point.
 * @param yp: y coordinate of the point.
 * @param r: radius of the circle.
 */
bool is_inside_circle(S &xc, S &yc, S &xp, S &yp, US &r)
{
    // 'd' is the square of the distance from the circle's center
    // to the point (or vice-versa (i.e. from the point to the
    // circle's center), obvs).
    US d = (xp - xc) * (xp - xc) + (yp - yc) * (yp - yc);
    return d <= r * r;
}


void detonate(S &x, S &y, US &pow)
{
    for (US i = 0; i < n; ++i)
    {
        if (is_inside_circle(x, y, atts[i].line, atts[i].col, pow) &&
            !is_detonated[i] && !(atts[i].line == x && atts[i].col == y))
        {
            is_detonated[i] = 1;
            ++nr_detonated_bombs;
            detonate(atts[i].line, atts[i].col, atts[i].pow);
        }
    }
}


int main()
{
    std::ifstream fisierIN("bomber.in");
    fisierIN >> n >> I;
    for (US i = 0; i < n; ++i)
    {
        fisierIN >> atts[i].line >> atts[i].col >> atts[i].pow;
    }

    // I - 1 because the indices of 'atts' begin at 0.
    detonate(atts[I - 1].line, atts[I - 1].col, atts[I - 1].pow);
    std::ofstream fisierOUT("bomber.out");
    fisierOUT << n - nr_detonated_bombs;
}


// ID: #841.