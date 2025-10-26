#include <fstream>
#include <numeric>
#include <vector>
using namespace std;
using ULL = unsigned long long;
vector<ULL> prime_facs_map, exps;
int A, B;
short n;


ULL my_multiply(const ULL a, const ULL b)
{
    return a * (b + 1);
}


// I think there's another way to do this (shown in the official solution)
// which might also be applied to other problems!
void get_divs(short cur_index, ULL cur_divisor)
{
    static ofstream fout("descmult.out");
    
    if (cur_index == n)
    {
        // If we get here, we are sure to have 'cur_divisor' <= B, because
        // of what we did below, in the 'for'.
        if (A <= cur_divisor)
        {
            fout << cur_divisor << " ";
        }
        return;
    }

    for (short i = 0; i <= exps[cur_index]; ++i)
    {
        get_divs(cur_index + 1, cur_divisor);
        if (cur_divisor * prime_facs_map[cur_index] <= B)
        {
            cur_divisor *= prime_facs_map[cur_index];
        }
        else
        {
            // From here on, if we were to continue, we'd just get
            // divisors bigger than B, so there is no reason to do that,
            // but instead check if we can get lower divisors (otherwise
            // we just stop).
            // It is in fact a crucial optimisation, since with this,
            // we're kind of only getting what we're searching for (except
            // we're not "beginning" with divisors from A, but rather "building"
            // them from 1, and in the case that their current value surpassed B,
            // we try other divisors <= B), i.e. divisors between A and B,
            // and checking all of them etc. which is definitely very slow and
            // which we don't need. I'm not sure a similar optimisation for A
            // is possible, by the way, but in any case, it'd be a little more
            // complex to do, I reckon.
            return;
        }
    }
}


int main()
{
    ifstream fin("descmult.in");

    short C;
    fin >> C >> n >> A >> B;
    for (short i = 0, prime_fac; i < n; ++i)
    {
        fin >> prime_fac;

        prime_facs_map.emplace_back(prime_fac);
    }
    for (short i = 0, exp; i < n; ++i)
    {
        fin >> exp;

        exps.emplace_back(exp);
    }

    switch (C)
    {
    case 1:
    {
        ofstream fout("descmult.out");
        
        // See a possible implementation of 'std::accumulate' to better
        // understand this (and why the binary function is like that, too);
        // E.g. https://en.cppreference.com/w/cpp/algorithm/accumulate,
        // or, without the std::move, which doesn't really matter to us in this case:
        // https://www.cplusplus.com/reference/numeric/accumulate/, at the cost of
        // possible slight innacuracy.
        // Important note: it's important for '1' to be of a type which *can* hold
        // the final result, as '1' will in fact be the beginning value of the
        // beginning variable (called 'init' in those links) into which the values
        // so far will be held; as the result can surpass 2^32 -1 (int limit), we need
        // to declare its starting value accordingly (since, I reckon, its type will be
        // inferred from that of the starting value).
        fout << accumulate(begin(exps), end(exps), 1ULL, my_multiply);
        
        break;
    }
        
    default:
        get_divs(0, 1);
    }
}


// Note: we can't just "build" the number from its prime factors and then get
// its divisors in ~O(sqrt(nr)) since there is no guarantee anywhere that the
// number won't surpass 2^64 - 1 (which it does, in the tests! (not sure if it
// does in all of them, though))


// ID: #2494.