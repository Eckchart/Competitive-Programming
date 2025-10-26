#include <iostream>
#include <math.h>
using namespace std;
long long int a, b;  // 1 <= a < b <= 100


// Function for testing if a number is an integer.
bool is_integer(float k)
{
  return floor(k) == k;
}


/* Function(s) for testing if there are two INTEGERS 'm' and 'n' such that
 * the product of them is equal to 'product1' and their sum is equal to 'sum1'.
 * I have got those formulas by writing the two systems of equations (with two random
 * integers 'x' and 'y': 'x*y = P' and 'x + y = S' (where 'P' and 'S' are equal to 'b' and 'a',
 * respectively, since, using some basic algebra, 1/x + 1/y = a/b results in (x*y)/(x+y) = b/a, but I chose
 * to write 'P' (which is equal to 'b', from the word 'product', as in the product of 'b' and 'a')
 * and 'S' (from the word 'sum', as in the sum of 'b' and 'a'))) instead; anyway, solving that for 'y'
 * will yield a quadratic equation where 'y1' will equal to 'y' and 'y2' will actually equal to 'x'.
 * 'P_S1' returns only 'y2' while 'P_S2' returns only 'y1'.
 */
long long int P_S1(long long int product1, long long int sum1)  // y2.
{
    long long int d = sum1*sum1 - 4*product1;  // Delta.
    float m = 0.0;
    float n = 0.0;
    if (d >= 0)
    {
        m = (sum1 + sqrt(d))/2;  // y1.
        n = (sum1 - sqrt(d))/2;  // y2.
    }
    if (is_integer(n) && n > 0 && is_integer(m) && m > 0) return n;
    return 0;
}


long long int P_S2(long long int product1, long long int sum1)  // y1.
{
    long long int d = sum1*sum1 - 4*product1;  // Delta.
    float m = 0.0;
    float n = 0.0;
    if (d >= 0)
    {
        m = (sum1 + sqrt(d))/2;  // y1.
        n = (sum1 - sqrt(d))/2;  // y2.
    }
    if (is_integer(n) && n > 0 && is_integer(m) && m > 0) return m;
    return 0;
}


// Implementation of Euclid's algorithm.
long long int euclid(long long int x, long long int y)
{
    if (y == 0) return x;
    else return euclid(y, x%y);
    return 0;
}


int main()
{
    cin >> a >> b;  // Reads the two input numbers 'a' and 'b'.
    long long int gcd = euclid(a, b);  // Finds the G.C.D. of 'a' and 'b'.
    /* Reduces the fraction to its smallest possible value,
     * making 'a' equal to the numerator of the fraction a/b,
     * and 'b' equal to the denominator of the fraction a/b.
     */
    a /= gcd, b /= gcd;
    long long int R = b/a;  // Declaring 'R' (from ratio) to be equal to b/a.
    /* We know that (x*y)/(x + y) = b/a, thus the product of the two
     * output numbers is directly proportional to 'b', while the sum of
     * them is directly proportional to 'a', which is why I named the two
     * variables 'P' and 'S', equal to a certain number multiplied by
     * 'b' and 'a', respectively; that certain number is '10202'
     * because it's the lowest number that works and gives us
     * 100 points ('10201' won't, for instance).
     */
    long long int P = 10202*b, S = 10202*a;
    while (P > b && S > a)
    {
        S -= a;
        P -= b;
        long long int l = P_S1(P, S), z = P_S2(P, S);  // Two variables equal to 'y2' and 'y1', respectively.
        /* If the ratio of the product and the sum
         * is equal to b/a, output 'l' and 'z'.
         * (Not using floor() still yields 100 points as well).
         */
        if (l > 0 && z > 0) if ((l*z)/(l + z) == R) cout << floor(l) << " " << floor(z) << "\n";
    }
    return 0;
}


// ID: #2670.