#include <iostream>
#include <algorithm>
#include <string>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
// If you have only one ingredient req. to make the hambuger,
// and the given nr. of pieces of that ingredient is 100 (max. nr),
// and to buy one piece of that ingredient is 1 (min. nr), and 'r' is
// 10^12, then you'll need just 1 ruble to make a hambuger, which is 10^12
// to start off, plus the 100 that you can make without buying anything.
const LL MAX_NR_HAMB = 1e12 + 1e2;
int given_bread, given_sausage, given_cheese;
int price_bread, price_sausage, price_cheese;
int hamb_bread, hamb_sausage, hamb_cheese;


LL get_price_ingred_to_buy(const LL nr_hambs)
{
    return max(0LL, hamb_bread * nr_hambs - given_bread) * price_bread
           + max(0LL, hamb_sausage * nr_hambs - given_sausage) * price_sausage
           + max(0LL, hamb_cheese * nr_hambs - given_cheese) * price_cheese;
}


LL solve(const LL &r)
{
    LL left = 0, right = MAX_NR_HAMB, nr_hambs;
    LL res = 0;
    while (left <= right)
    {
        nr_hambs = left + (right - left) / 2;
        LL price_to_buy_nr_hambs = get_price_ingred_to_buy(nr_hambs);

        if (price_to_buy_nr_hambs <= r)
        {
            res = nr_hambs;
            left = nr_hambs + 1;
        }
        else
        {
            right = nr_hambs - 1;
        }
    }

    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    string recipe;
    cin >> recipe;
    cin >> given_bread >> given_sausage >> given_cheese;
    cin >> price_bread >> price_sausage >> price_cheese;
    LL r;
    cin >> r;

    hamb_bread = count(begin(recipe), end(recipe), 'B');
    hamb_sausage = count(begin(recipe), end(recipe), 'S');
    hamb_cheese = count(begin(recipe), end(recipe), 'C');

    cout << solve(r);
}
