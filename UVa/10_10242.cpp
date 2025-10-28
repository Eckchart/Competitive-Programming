#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;


struct Point
{
    double x, y;
};


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    Point A, B, C, D, repeating, other1, other2;
    // Done this using midpoints of the diagonals (since the intersecting point of the
    // diagonals "cuts" each diagonal in 2 equal segments).
    while (cin >> A.x >> A.y >> B.x >> B.y >> C.x >> C.y >> D.x >> D.y)
    {
        if (B.x == A.x && B.y == A.y)
        {
            repeating = A;  // or B
            other1 = C;
            other2 = D;
        }
        else if (C.x == A.x && C.y == A.y)
        {
            repeating = A;  // or C
            other1 = B;
            other2 = D;
        }
        else if (D.x == A.x && D.y == A.y)
        {
            repeating = A;  // or D
            other1 = B;
            other2 = C;
        }
        else if (D.x == B.x && D.y == B.y)
        {
            repeating = B;  // or D
            other1 = A;
            other2 = C;
        }
        else if (C.x == B.x && C.y && B.y)
        {
            repeating = B;  // or C
            other1 = A;
            other2 = D;
        }
        else if (D.x == C.x && D.y == C.y)
        {
            repeating = C;  // or D
            other1 = A;
            other2 = B;
        }
        cout << setprecision(3) << fixed << other1.x + other2.x - repeating.x << " " << other1.y + other2.y - repeating.y << "\n";
    }
}
