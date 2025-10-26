#include <fstream>
unsigned n, m;  // 1 <= n, m <= 100
unsigned A[101][101];
char chrs[3] = {'E', 'C'};

int main()
{
    std::ifstream fisierIN("croco.in");
    fisierIN >> n >> m;
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    fisierIN.close();
    
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0)
            {
                A[i][j] = 'A';
            }
            else
            {
                if (i % 2 != 0)
                {
                    A[i][j] = chrs[j % 2];
                }
                else
                {
                    A[i][j] = chrs[!(j % 2)];
                }
            }
        }
    }

    std::ofstream fisierOUT("croco.out");
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            fisierOUT << char(A[i][j]) << " ";
        }
        fisierOUT << "\n";
    }
    fisierOUT.close();
    return 0;
}


// ID: #840.