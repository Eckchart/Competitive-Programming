#include <fstream>
#include <set>
#include <vector>
using namespace std;
// vector cu elemente de tip set (multime); elementele container-ului
// set nu se vor repeta si vor fi mereu in ordine crescatoare.
vector<set<int>> graf;
int n;


int main()
{
    ifstream fin("listavecini.in");

    fin >> n;
    // alocam n + 1 locuri (indexarea incepe de la 1)
    graf.resize(n + 1);

    int i, j;
    while (fin >> i >> j)
    {
        graf[i].insert(j);
        graf[j].insert(i);
    }

    ofstream fout("listavecini.out");
    for (int i = 1; i <= n; ++i)
    {
        fout << graf[i].size() << " ";
        for (int nod_vecin : graf[i])
        {
            fout << nod_vecin << " ";
        }
        fout << "\n";
    }
}


// ID: #414.