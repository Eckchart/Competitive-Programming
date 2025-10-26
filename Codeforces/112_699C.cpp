#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
const short MAX_ARR_SIZE = 1e2;
short n, res;
vector<short> a;
int mem[MAX_ARR_SIZE + 1][3];


// BTW: if option = 0, then we last chose to do contest;
//      if option = 1, then we last chose to go to gym;
//      if option = 2, then we last chose to rest (thus we can try
//      anything for the next index (i.e. either gym or contest)).
int solve(const short &index, const short &last_option)
{
    if (index == n) // base
    {
        return 0;
    }


    // ===============================================

    // Dynamic Programming Optimisation: Memoisation.
    // Not too complicated in this case :)
    int &res = mem[index][last_option];

    if (res != -1)
    {
        return res;
    }

    // ================================================


    // logic; i.e., solving the problem itself via recursion.
    if (last_option == 0)
    {
        if (a[index] == 2 || a[index] == 3)
        {
            res = max(res, 1 + solve(index + 1, 1));
        }
        else
        {
            // it'll be either 0 or 1, and because of where we are when
            // we get here, we aren't able to choose anything but to rest.
            res = max(res, solve(index + 1, 2));
        }
    }
    else if (last_option == 1)
    {
        if (a[index] == 1 || a[index] == 3)
        {
            res = max(res, 1 + solve(index + 1, 0));
        }
        else
        {
            // it'll be either 0 or 2, and because of where we are when
            // we get here, we aren't able to choose anything but to rest.
            res = max(res, solve(index + 1, 2));
        }
    }
    else
    {
        if (a[index] == 1)
        {
            res = max(res, 1 + solve(index + 1, 0));
        }
        else if (a[index] == 2)
        {
            res = max(res, 1 + solve(index + 1, 1));
        }
        else
        {
            res = max({res, solve(index + 1, 0), solve(index + 1, 1)});
        }
    }

    return res;
}


int main()
{
    // Initialise with impossible value, i.e. some sentinel value.
    memset(mem, -1, sizeof mem);
    
    cin.sync_with_stdio(0);

    cin >> n;

    for (short i = 0; i < n; ++i)
    {
        short event;
        cin >> event;

        a.emplace_back(event);
    }

    cout << n - solve(0, 2);
}
