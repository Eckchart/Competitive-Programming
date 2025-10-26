#include <iostream>
// MOD_NR needs to be strictly less than floor((2^64 - 1) / 10^4),
// because otherwise, if we would have a modulus large enough, the
// user could just enter that modulus - 1 a bunch of times, such
// that our ULL variables would overflow (since if you enter
// the modulus - 1, mod the modulus, you still just get the
// modulus - 1, and since the upper limit is not more than
// 2^64 - 1 and we can enter 10000 values for each variable,
// it results in that upper bound (also I guess it's better
// if the modulus is prime, so that we don't encounter
// any divisors of the number (of course we already sorted
// it out for multiples), but I seriously think the program
// gets accepted for literally any modulus in the interval [1, 2^64)!)
/// That number seems to be '1844674407370903'.
// It's also better (*I think*) if the number is as big as possible,
// since then, we won't have to "use" the 'multiple_of_quotient_...'
// variables as much, though I'm pretty sure that doesn't really
// matter that much, since we still check for conditions and stuff
// regardless.
constexpr unsigned long long MOD_NR = 1844674407370903;
// The 2 * n + 3 * m numbers are less than or equal to pow(2, 63).
unsigned short n, m;  // 1 <= n, m <= 10.000
unsigned long long
x, total_monster_def = 0, total_monster_atk = 0,
coeff_of_quotient_def = 0, coeff_of_quotient_atk = 0,
armour_def, sword_atk, min_price = 0;
// Assume we can beat all the monsters with the initial set.
bool can_beat_all_monsters = true;


int main()
{
    std::cin >> n;
    for (unsigned short i = 0; i < n; ++i)
    {
        for (unsigned short j = 0; j < 2; ++j)
        {
            std::cin >> x;
            // monster defence.
            if (!j)
            {
                total_monster_def += x % MOD_NR;
                if (x >= MOD_NR)
                {
                    coeff_of_quotient_def += x / MOD_NR; 
                }
            }

            // monster attack.
            else
            {
                total_monster_atk += x % MOD_NR;
                if (x >= MOD_NR)
                {
                    coeff_of_quotient_atk += x / MOD_NR;
                }
            }
        }
    }
    // because (x + y) % m = (x % m + y % m) % m, and not just
    // x % m + y % m (and this applies for any number of terms).
    total_monster_def %= MOD_NR, total_monster_atk %= MOD_NR;

    std::cin >> m;
    for (unsigned short i = 0; i < m; ++i)
    {
        std::cin >> armour_def >> sword_atk >> x;
        
        if (coeff_of_quotient_atk >= armour_def / MOD_NR)
        {
            if (coeff_of_quotient_atk == armour_def / MOD_NR)
            {
                if (total_monster_atk > armour_def % MOD_NR)
                {
                    can_beat_all_monsters = false;
                }
            }
            else
            {
                can_beat_all_monsters = false;
            }
        }

        if (coeff_of_quotient_def >= sword_atk / MOD_NR)
        {
            if (coeff_of_quotient_def == sword_atk / MOD_NR)
            {
                if (total_monster_def > sword_atk % MOD_NR)
                {
                    can_beat_all_monsters = false;
                }
            }
            else
            {
                can_beat_all_monsters = false;
            }
        }

        // The very first price gets to be the minimum price 
        // by default IFF we CAN defeat all the monsters.
        if ((can_beat_all_monsters && x < min_price) ||
            (can_beat_all_monsters && min_price == 0))
        {
            min_price = x;
        }
        can_beat_all_monsters = true;  // Resetting.
    }
    // i.e. if `min_price`'s default value (0) HAS changed.
    if (min_price)
    {
        std::cout << min_price;
    }
    else
    {
        std::cout << -1;
    }
    return 0;
}


// ID: #2729!