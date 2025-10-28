// Explanation:
// 'https://stackoverflow.com/questions/33705785', 'https://stackoverflow.com/questions/10670379'.
// This is O(1) btw (not hard to see).
#include <assert.h>


// This can also work with negative numbers, in which case
// you'll have to make everything of a signed type!
long long xor_sum(long long a, long long b)
{
    assert(b >= a);

    auto f = [](long x)
    {
        switch (x & 3)
        {
        case 0:
            return x;
        case 1:
            return 1L;
        case 2:
            return x + 1;

        default:  // case 3
            return 0L;
        }
    };
    return f(a - 1) ^ f(b);
}
