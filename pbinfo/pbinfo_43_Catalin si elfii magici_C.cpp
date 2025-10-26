#include <fstream>
#include <algorithm>
using namespace std;
unsigned short int x, y, z;  // 0 <= x, y, z <= 9

int main()
{
    ifstream fisierIN("elfii.in");
    fisierIN >> x >> y >> z;
    fisierIN.close();
    ofstream fisierOUT("elfii.out");

    if ((x%2 != 0 && y%2 != 0 && z%2 != 0) || (x == 0 && y == 0 && z == 0)) fisierOUT << "Poate data viitoare!";

    if (((x%2 == 0 && y%2 != 0 && z%2 != 0) || (y%2 == 0 && x%2 != 0 && z%2 != 0) || (z%2 == 0 && x%2 != 0 && y%2 != 0))
    && (x != 0 && y != 0 && z != 0))
    {
        fisierOUT << 2 << "\n";

        if (x%2 == 0)
        {
            if (max({x, y, z}) == x && min({x, y, z}) == y && y != z) fisierOUT << z*100 + y*10 + x;
            if (max({x, y, z}) == x && min({x, y, z}) == z && y != z) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == y && min({x, y, z}) == x && y != z) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == y && min({x, y, z}) == z && y != z) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == z && min({x, y, z}) == x && y != z) fisierOUT << z*100 + y*10 + x;
            if (max({x, y, z}) == z && min({x, y, z}) == y && y != z) fisierOUT << z*100 + y*10 + x;
        }
        if (y == z) fisierOUT << y*100 + z*10 + x;

        if (y%2 == 0)
        {
            if (max({x, y, z}) == x && min({x, y, z}) == y && x != z) fisierOUT << x*100 + z*10 + y;
            if (max({x, y, z}) == x && min({x, y, z}) == z && x != z) fisierOUT << x*100 + z*10 + y;
            if (max({x, y, z}) == y && min({x, y, z}) == x && x != z) fisierOUT << z*100 + x*10 + y;
            if (max({x, y, z}) == y && min({x, y, z}) == z && x != z) fisierOUT << x*100 + z*10 + y;
            if (max({x, y, z}) == z && min({x, y, z}) == y && x != z) fisierOUT << z*100 + x*10 + y;
            if (max({x, y, z}) == z && min({x, y, z}) == x && x != z) fisierOUT << z*100 + x*10 + y;
        }
        if (x == z) fisierOUT << x*100 + z*10 + y;

        if (z%2 == 0)
        {
            if (max({x, y, z}) == x && min({x, y, z}) == z && x != y) fisierOUT << x*100 + y*10 + z;
            if (max({x, y, z}) == x && min({x, y, z}) == y && x != y) fisierOUT << x*100 + y*10 + z;
            if (max({x, y, z}) == y && min({x, y, z}) == z && x != y) fisierOUT << y*100 + x*10 + z;
            if (max({x, y, z}) == y && min({x, y, z}) == x && x != y) fisierOUT << y*100 + x*10 + z;
            if (max({x, y, z}) == z && min({x, y, z}) == x && x != y) fisierOUT << y*100 + x*10 + z;
            if (max({x, y, z}) == z && min({x, y, z}) == y && x != y) fisierOUT << x*100 + y*10 + z;
        }
        if (x == y) fisierOUT << x*100 + y*10 + z;
    }

    if (((x%2 == 0 && y%2 == 0 && z%2 != 0) || (x%2 == 0 && y%2 != 0 && z%2 == 0) || (x%2 != 0 && y%2 == 0 && z%2 == 0))
    && (x != 0 && y != 0 && z != 0))
    {
        fisierOUT << 4 << "\n";

        if (x%2 == 0 && y%2 == 0)
        {
            if (max({x, y, z}) == z && min({x, y, z}) == x && x != y) fisierOUT << z*100 + y*10 + x;
            if (max({x, y, z}) == z && min({x, y, z}) == y && x != y) fisierOUT << z*100 + x*10 + y;
            if (max({x, y, z}) == y && min({x, y, z}) == x && x != y) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == y && min({x, y, z}) == z && x != y) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == x && min({x, y, z}) == y && x != y) fisierOUT << x*100 + z*10 + y;
            if (max({x, y, z}) == x && min({x, y, z}) == z && x != y) fisierOUT << x*100 + z*10 + y;
        }
        if (x%2 == 0 && y%2 == 0 && x == y)
        {
            if (z > x) fisierOUT << z*100 + x*10 + y;
            if (z < x) fisierOUT << x*100 + z*10 + y;
        }
        if (x%2 == 0 && z%2 == 0)
        {
            if (max({x, y, z}) == y && min({x, y, z}) == x && x != z) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == y && min({x, y, z}) == z && x != z) fisierOUT << y*100 + x*10 + z;
            if (max({x, y, z}) == z && min({x, y, z}) == x && x != z) fisierOUT << z*100 + y*10 + x;
            if (max({x, y, z}) == z && min({x, y, z}) == y && x != y) fisierOUT << z*100 + y*10 + x;
            if (max({x, y, z}) == x && min({x, y, z}) == z && x != z) fisierOUT << x*100 + y*10 + z;
            if (max({x, y, z}) == x && min({x, y, z}) == y && x != z) fisierOUT << x*100 + y*10 + z;
        }
        if (x%2 == 0 && z%2 == 0 && x == z)
        {
            if (y > x) fisierOUT << y*100 + x*10 + z;
            if (y < x) fisierOUT << x*100 + y*10 + z;
        }
        if (y%2 == 0 && z%2 == 0)
        {
            if (max({x, y, z}) == x && min({x, y, z}) == y && y != z) fisierOUT << x*100 + z*10 + y;
            if (max({x, y, z}) == x && min({x, y, z}) == z && y != z) fisierOUT << x*100 + y*10 + z;
            if (max({x, y, z}) == z && min({x, y, z}) == y && y != z) fisierOUT << z*100 + x*10 + y;
            if (max({x, y, z}) == z && min({x, y, z}) == x && y != z) fisierOUT << z*100 + x*10 + y;
            if (max({x, y, z}) == y && min({x, y, z}) == z && y != z) fisierOUT << y*100 + x*10 + z;
            if (max({x, y, z}) == y && min({x, y, z}) == x && y != z) fisierOUT << y*100 + x*10 + z;
        }
        if (y%2 == 0 && z%2 == 0 && y == z)
        {
            if (x > y) fisierOUT << x*100 + y*10 + z;
            if (x < y) fisierOUT << y*100 + x*10 + z;
        }
    }

    if (x%2 == 0 && y%2 == 0 && z%2 == 0 && x != 0 && y != 0 && z != 0)
    {
        fisierOUT << 6 << "\n";

        if (x != y && x != z && y != z)
        {
            if (max({x, y, z}) == x && min({x, y, z}) == z) fisierOUT << x*100 + y*10 + z;
            if (max({x, y, z}) == x && min({x, y, z}) == y) fisierOUT << x*100 + z*10 + y;
            if (max({x, y, z}) == y && min({x, y, z}) == z) fisierOUT << y*100 + x*10 + z;
            if (max({x, y, z}) == y && min({x, y, z}) == x) fisierOUT << y*100 + z*10 + x;
            if (max({x, y, z}) == z && min({x, y, z}) == y) fisierOUT << z*100 + x*10 + y;
            if (max({x, y, z}) == z && min({x, y, z}) == x) fisierOUT << z*100 + y*10 + x;
        }

        if (x == y && y == z) fisierOUT << x*100 + y*10 + z;
        if (x == y && x != z && y != z)
        {
            if (z > x) fisierOUT << z*100 + x*10 + y;
            if (z < x) fisierOUT << x*100 + y*10 + z;
        }
        if (x == z && x != y && z != y)
        {
            if (y > x) fisierOUT << y*100 + x*10 + z;
            if (y < x) fisierOUT << x*100 + z*10 + y;
        }
        if (y == z && y != x && z != x)
        {
            if (x > y) fisierOUT << x*100 + y*10 + z;
            if (x < y) fisierOUT << y*100 + z*10 + x;
        }
    }

    if ((x != 0 && y == 0 && z == 0) || (x == 0 && y != 0 && z == 0) || (x == 0 && y == 0 && z != 0))
    {
        if (x != 0 && y == 0 && z == 0) fisierOUT << 2 << "\n" << x*100;
        if (x == 0 && y != 0 && z == 0) fisierOUT << 2 << "\n" << y*100;
        if (x == 0 && y == 0 && z != 0) fisierOUT << 2 << "\n" << z*100;
    }

    if ((x != 0 && y == 0 && z != 0 && x%2 == 0 && z%2 == 0) || (x != 0 && y != 0 && z == 0 && x%2 == 0 && y%2 == 0)
    || (x == 0 && y != 0 && z != 0 && y%2 == 0 && z%2 == 0))
    {
        fisierOUT << 4 << "\n";

        if (x != 0 && y == 0 && z != 0 && x%2 == 0 && z%2 == 0) fisierOUT << max(x, z)*100 + min(x, z)*10;
        if (x != 0 && y != 0 && z == 0 && x%2 == 0 && z%2 == 0) fisierOUT << max(x, y)*100 + min(x, y)*10;
        if (x == 0 && y != 0 && z != 0 && x%2 == 0 && z%2 == 0) fisierOUT << max(y, z)*100 + min(y, z)*10;
    }

    if ((x != 0 && y == 0 && z != 0 && x%2 != 0 && z%2 == 0) || (x != 0 && y == 0 && z != 0 && x%2 == 0 && z%2 != 0)
    || (x != 0 && y != 0 && z == 0 && x%2 != 0 && y%2 == 0) || (x != 0 && y != 0 && z == 0 && x%2 == 0 && y%2 != 0)
    || (x == 0 && y != 0 && z != 0 && y%2 != 0 && z%2 == 0) || (x == 0 && y != 0 && z != 0 && y%2 == 0 && z%2 != 0))
    {
        fisierOUT << 3 << "\n";

        if ((x != 0 && y == 0 && z != 0 && x%2 != 0 && z%2 == 0) || (x != 0 && y == 0 && z != 0 && x%2 == 0 && z%2 != 0))
        {
            fisierOUT << max(x, z)*100 + min(x, z)*10;
        }
        if ((x != 0 && y != 0 && z == 0 && x%2 != 0 && y%2 == 0) || (x != 0 && y != 0 && z == 0 && x%2 == 0 && y%2 != 0))
        {
            fisierOUT << max(x, y)*100 + min(x, y)*10;
        }
        if ((x == 0 && y != 0 && z != 0 && z%2 != 0 && y%2 == 0) || (x == 0 && y != 0 && z != 0 && z%2 == 0 && y%2 != 0))
        {
            fisierOUT << max(y, z)*100 + min(y, z)*10;
        }
    }
    if ((x != 0 && y == 0 && z != 0 && x%2 != 0 && z%2 != 0) || (x != 0 && y != 0 && z == 0 && x%2 != 0 && y%2 != 0)
    || (x == 0 && y != 0 && z != 0 && y%2 != 0 && z%2 != 0))
    {
        fisierOUT << 2 << "\n";

        if (x != 0 && y == 0 && z != 0 && x%2 != 0 && z%2 != 0) fisierOUT << max(x, z)*100 + min(x, z)*10;
        if (x != 0 && y != 0 && z == 0 && x%2 != 0 && y%2 != 0) fisierOUT << max(x, y)*100 + min(x, y)*10;
        if (x == 0 && y != 0 && z != 0 && y%2 != 0 && z%2 != 0) fisierOUT << max(y, z)*100 + min(y, z)*10;
    }
    fisierOUT.close();
    return 0;
}


// ID: #1934.
