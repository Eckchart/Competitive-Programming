#include <iostream>
unsigned long n;  // 2 <= n <= 2^30


// 'prob' -> problem
unsigned long prob(unsigned long nr)
{
    // 'res' -> result, i.e. the number the problem asks for.
    unsigned long res = 1;
    if (nr % 2 == 0)
    {
        res *= 2;
        nr /= 2;
        while (nr % 2 == 0)
        {
            nr /= 2;
        }
    }
    for (unsigned long fac = 3; fac * fac <= nr; fac += 2)
    {
        if (nr % fac == 0)
        {
            res *= fac;
            nr /= fac;
            while (nr % fac == 0)
            {
                nr /= fac;
            }
        }
    }

    // If 'nr' has a prime factor greater than the square root of 'nr',
    // that means that after the 'for' block, 'nr' will be exactly that
    // prime factor; otherwise, we will have divided 'nr' by all of its
    // factors, which is like dividing 'nr' by itself, which means that
    // 'nr' will be 1 (in the case that it didn't have a prime factor
    // greater than its square root). In either case, outputting 'res * nr'
    // yields the correct answer. This also applies if the initial 'nr'
    // were prime (it's not hard to see that 'nr' won't be changed in any
    // way in the 'for' block if it were prime beforehand), and since
    // 'res' will obviously be 1, we will get 'nr' itself.
    return res * nr;
}


int main()
{
    std::cin >> n;
    std::cout << prob(n);
    return 0;
}


// ID: #2821.