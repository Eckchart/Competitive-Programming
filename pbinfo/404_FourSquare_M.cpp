#include <fstream>
#include <string>
using namespace std;
using pii = pair<int, int>;
char A[4][5][6];
pii pos[150][2];


int main()
{
    ifstream fin("foursquare.in");
    
    for (int nr_matrice = 0; nr_matrice < 4; ++nr_matrice)
    {
        for (int i = 0; i < 5; ++i)
        {
            fin >> A[nr_matrice][i];
            if (nr_matrice == 0 || nr_matrice == 3)
            {
                for (int j = 0; j < 5; ++j)
                {
                    pos[A[nr_matrice][i][j]][nr_matrice % 2] = {i, j};
                }
            }
        }
    }
    
    string mesaj;
    fin >> mesaj;

    ofstream fout("foursquare.out");

    for (int i = 0; i < mesaj.size(); i += 2)
    {
        int a = pos[mesaj[i]][0].first, b = pos[mesaj[i]][0].second;
        int c = pos[mesaj[i + 1]][1].first, d = pos[mesaj[i + 1]][1].second;
        
        fout << A[1][a][d] << A[2][c][b];
    }
}
