// Implementation of the Extended Euclidean algorithm in C++.
#include <iostream>
using LL = long long;


// PS: When you make it return a value, 
// you should probably always make all the variables
// inside the function a signed type.
// NOTE: THIS IS THE ITERATIVE VERSION . . .
void ext_gcd(LL a, LL b)
{
    // 'old_r' = r(i - 2), 'r' = r(i - 1), 'new_r' = r(i)
    // and so on for every variable BESIDES 'q' which
    // is simply q(i) [the stuff in parentheses is a subscript].
    // Knowing this, and these five identities (of which one is
    // rather kind of just useless):
    // r(i - 2) = r(i - 1) * q(i) + r(i)
    // s(i) = s(i - 2) - s(i - 1) * q(i)
    // t(i) = t(i - 2) - t(i - 1) * q(i)
    // q(i) = floor(r(i - 2) / r(i - 1))
    // r(i) = r(i - 2) % r(i - 1)
    LL old_r = a, r = b;
    LL old_s = 1, s = 0;
    LL old_t = 0, t = 1;
    LL q, new_r, new_s, new_t;
    while (r != 0)
    {
        q = old_r / r;  // i.e. floor(old_r / r)
        new_r = old_r % r;
        new_s = old_s - s * q;
        new_t = old_t - t * q;
        old_r = r, r = new_r;
        old_s = s, s = new_s;
        old_t = t, t = new_t;
        std::cout << "q: " << q << "\nnew_r: " << new_r << "\nnew_s: " << new_s <<
                     "\nnew_t: " << new_t << "\nold_r: " << old_r << "\nold_s: " << old_s <<
                     "\nold_t: " << old_t << "\nr: " << r << "\ns: " << s << "\nt: " << t << "\n\n";
    }
    // 'old_s' corresponds to 'x', which in this case, is
    // the coefficient of 'a'; 'old_t' corresponds to the other.
    std::cout << "Bezout coefficients: " << old_s << " " << old_t << "\n";
    std::cout << "GCD: " << old_r << "\n";
    // Yes, you could have also put 'new_t' and 'new_s', respectively;
    // however, their signs might not be right (e.g. if both 'a' and 'b'
    // are positive, one of 'new_t' or 'new_s' might be negative instead
    // of positive (though the number itself is still correct (i.e.
    // the absolute values of 'new_t' / 'new_s' still represent the
    // quotients by the GCD of 'a' and 'b', though only when they're
    // POSITIVE. However, doing that division is guaranteed to give us
    // the correct result regardless of the sign(s) of 'a' and 'b' and
    // it's like O(1) anyway, so not much difference at all.
    std::cout << "Quotients by the GCD: " << a / old_r << " " << b / old_r;
}


int main()
{
    // ext_gcd(15, -10);
    ext_gcd(8, 37);
    return 0;
}


// EXPLANATION OF THE ALGORITHM:

// Define the following sequences:
// { q(i) }, { r(i) }, { s(i) }, { t(i) } and set r(0) = a and r(1) = b. Set i = 2, which
// we'll increase at the end of every iteration.

// We will find in every iteration q(i), r(i), s(i), t(i) such that
// r(i - 2) = r(i - 1) * q(i) + r(i), 0 <= r(i) < r(i - 1), by using a division algorithm.

// We will also want to write r(i) as a linear combination of 'a' and 'b', i.e.
// r(i) = s(i) * a + t(i) * b,              (0)
// and since:
// r(i) = r(i - 2) - r(i - 1) * q(i)        (1)
// r(i - 2) = s(i - 2) * a + t(i - 2) * b   (2)
// r(i - 1) = s(i - 1) * a + t(i - 1) * b   (3)
// then, by (1), (2) and (3), we have:
// r(i) = s(i - 2) * a + t(i - 2) * b - (s(i - 1) * a + t(i - 1) * b) * q(i) =
//      = s(i - 2) * a - q(i) * s(i - 1) * a + t(i - 2) * b - q * t(i - 1) * b =
//      = (s(i - 2) - s(i - 1) * q(i)) * a + (t(i - 2) - t(i - 1) * q(i)) * b.

// Therefore, we obtain:
// s(i) = s(i - 2) - s(i - 1) * q(i)
// t(i) = t(i - 2) - t(i - 1) * q(i)
// because of (0), which isn't hard to see.

// We now need to find the initial values of the sequences { s(i) } & { t(i) } i.e.
// to find s(0), s(1) & t(0), t(1) in order to proceed further. By our definition
// of r(i), we have:
// a = r(0) = s(0) * a + t(0) * b => s(0) = 1 and t(0) = 0;
// b = r(1) = s(1) * a + t(1) * b => s(1) = 0 and t(1) = 1.

// Finally, we stop at the iteration where r(i - 1) = 0 (just like in the normal
// Euclidean algorithm). Let us call this iteration the 'n'th iteration of the
// algorithm. Therefore, we have (and yes, it is correct)
// r(n - 1) = 0   (4).
// That means that gcd(a, b) = gcd(r(0), r(1)) = gcd(r(1), r(2)) = ... =
// gcd(r(n - 2), r(n - 1)), and, by (4), we have:
// gcd(r(n - 2), r(n - 1)) = gcd(r(n - 2), 0) = r(n - 2); that means that
// gcd(a, b) = r(n - 2); that means that we have found our desired linear
// combination, which is:
// gcd(a, b) = r(n - 2) = s(n - 2) * a + t(n - 2) * b; s(n - 2) and t(n - 2)
// being the 'x' and 'y' (Bezout) coefficients we are looking for, r(n - 2)
// being the GCD of our two parameters.

// The algorithm is always finite, because the sequence { r(i) } is always decreasing,
// since we have 0 <= r(i) < r(i - 1) for 2 <= i < n - 1, so r(2) > r(3) > r(4) > ... >
// r(n - 2) > r(n - 1) = 0. At some moment, we reach the value of 0, since every
// r(i) is a[n] (positive) integer.
