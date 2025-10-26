#include <fstream>
using namespace std;


int main()
{
    ifstream cin("fb_fmi.in");
    ofstream cout("fb_fmi.out");

    int n, m, k;
    cin >> n >> m >> k;

    int grad[1001]{};
    bool exista_muchie[1001][1001]{};
    while (m--)
    {
        int i, j;
        cin >> i >> j;

        ++grad[i];
        ++grad[j];
        exista_muchie[i][j] = exista_muchie[j][i] = 1;
    }

    int nr_sterse = 0;
    for (int nod = 1; nod <= n; ++nod)
    {
        // If grad[nod] = 0, that means it's a deleted node.
        if (0 < grad[nod] && grad[nod] < k)
        {
            for (int nod2 = 1; nod2 <= n; ++nod2)
            {
                if (exista_muchie[nod][nod2])
                {
                    exista_muchie[nod][nod2] = exista_muchie[nod2][nod] = false;
                    if (--grad[nod2] == 0)
                    {
                        ++nr_sterse;
                    }
                }
            }

            grad[nod] = 0;
            nod = 0;
            ++nr_sterse;
        }
    }

    cout << n - nr_sterse << "\n";
    for (int nod = 1; nod <= n; ++nod)
    {
        if (grad[nod])
        {
            cout << nod << " ";
        }
    }
}


// nO sTl
