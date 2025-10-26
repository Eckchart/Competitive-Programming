#include <iostream>
#include <math.h>
using namespace std;
float a, b, c, A, B, C;  // 0 <= a, b, c <= 100

int main()
{
    cin >> a >> b >> c;
    A = pow(a, 2);
    B = pow(b, 2);
    C = pow(c, 2);
    if (a + b > c && a + c > b && b + c > a)
    {
        if (a == 0 || b == 0 || c == 0) cout << "nu este triunghi";
        if ((A + B == C) || (A + C == B) || (B + C == A)) cout << "triunghi dreptunghic";
        if ((c > a && c > b) && (A + B != C))
        {
            if (A + B < C) cout << "triunghi obtuzunghic";
            else (cout << "triunghi ascutitunghic");
        }
        if ((b > a && b > c) && (A + C != B))
        {
            if (A + C < B) cout << "triunghi obtuzunghic";
            else (cout << "triunghi ascutitunghic");
        }
        if ((a > b && a > c) && (B + C != A))
        {
            if (B + C < A) cout << "triunghi obtuzunghic";
            else (cout << "triunghi ascutitunghic");
        }
        if (a == b && b == c) cout << "triunghi ascutitunghic";
    }
    else (cout << "nu este triunghi");
    return 0;
}


// ID: #333.
