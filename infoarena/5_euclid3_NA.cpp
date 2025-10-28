#include <fstream>
#include <utility>
/* 1 <= T <= 100;
 * -1.000.000.000 <= a <= b <= 1.000.000.000;
 * -2.000.000.000 <= c <= 2.000.000.000, c != 0.
 */
unsigned T;
long long a, b, c, x, y, d;


// Returns a vector whose first element is the Bezout coefficient 'x',
// and whose second element is the Bezout coefficient 'y'.

// Extended Euclidean algorithm.
std::pair<long long, long long> ext_euclid_coeffs(long long a, long long b)
{
    long long old_r = a, r = b;
    long long old_s = 1, s = 0;
    long long old_t = 0, t = 1;
    long long q, new_r, new_s, new_t;
    while (r != 0)
    {
        q = old_r / r;
        new_s = old_s - s * q;
        new_t = old_t - t * q;
        new_r = old_r % r;
        old_r = r, r = new_r;
        old_s = s, s = new_s;
        old_t = t, t = new_t;
    }
    return { old_s, old_t };
}


// Simple (Original) non-recursive Euclidean algorithm.
long long euclid_gcd(long long x, long long y)
{
    long long z;
    while (y)  // i.e. while (y != 0)
    {
        z = x % y;
        x = y;
        y = z;
    }
    return x;
}


int main()
{
    std::ifstream fisierIN("euclid3.in");
    fisierIN >> T;
    std::ofstream fisierOUT("euclid3.out");
    for (unsigned i = 0; i < T; ++i)
    {
        fisierIN >> a >> b >> c;
        x = ext_euclid_coeffs(a, b).first;
        y = ext_euclid_coeffs(a, b).second;
        d = euclid_gcd(a, b);
        // given equation has no solution
        if (c % d != 0)
        {
            fisierOUT << "0 0\n";
        }
        // given equation has solution(s).
        else
        {
            // We basically multiply the equation by c / d,
            // see the problem's page for more information / 
            // a fuller explanation.
            x *= c / d, y *= c / d;
            fisierOUT << x << " " << y << "\n";
        }
    }
    return 0;
}


// done
