#include <iostream>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;
    // How much debt some node x has in total (i.e., how much
    // debt a person has in total, to every other person towards
    // which he has any kind of debt); if somebody owes any money
    // to node x, then the *total* amount of money that node x will
    // owe (i.e. total amount of debt person/node x has) will be calculated
    // *ALSO taking into account* the amount of money any other person owes
    // (has to give) to node x!
    // If 'person_debt[x] > 0', then node/person x doesn't have any kind of debt,
    // in fact he actually has a "surplus" of money (equal to person_debt[x]), thus
    // we don't need to count that, since the problem only requires that we
    // output the *DEBT* of each person (i.e. how much that person actually owes to
    // somebody, not how much is owed to him or anything else).
    vector<int> person_debt(n + 1);

    while (m--)
    {
        int i, j, money_owed;
        cin >> i >> j >> money_owed;

        person_debt[i] -= money_owed;
        person_debt[j] += money_owed;
    }

    int res = 0;
    for (const int &money : person_debt)
    {
        if (money < 0)
        {
            res += -money;
        }
    }

    cout << res;
}