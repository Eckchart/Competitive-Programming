#include <fstream>
unsigned short n;  // 0 < n < 9
unsigned short x[9];

std::ofstream fisierOUT("permutari.out");

// Check this link especially to understand all the functions
// (i.e. why they're necessary etc.):
// 'https://www.pbinfo.ro/?pagina=articole&subpagina=afisare&id=16597'


bool is_solution(unsigned short k)
{
    return k == n;
}


bool is_ok(unsigned short k)
{
    for (unsigned short i = 1; i < k; ++i)
    {
        if (x[i] == x[k])
        {
            return false;
        }
    }
    return true;
}


void write(unsigned short k)
{
    for (unsigned short i = 1; i <= k; ++i)
    {
        fisierOUT << x[i] << " ";
    }
    fisierOUT << "\n";
}


void back(unsigned short k)
{
    for (unsigned short i = 1; i <= n; ++i)
    {
        x[k] = i;
        if (is_ok(k))
        {
            if (is_solution(k))
            {
                write(k);
            }
            else
            {
                back(k + 1);
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("permutari.in");
    fisierIN >> n;
    fisierIN.close();
    back(1);
    fisierOUT.close();
    return 0;
}


// ID: #123.


// std::next_permutation() version:


/*

#include <fstream>
#include <algorithm>  // std::next_permutation
#include <vector>
unsigned short n;  // 0 < n < 9
std::vector<unsigned short> vec;

int main()
{
    std::ifstream fisierIN("permutari.in");
    fisierIN >> n;
    fisierIN.close();
    for (unsigned short i = 1; i <= n; ++i)
    {
        vec.push_back(i);
    }
    std::ofstream fisierOUT("permutari.out");
    // See the function's documentation for this.
    // It's a do-while because the arrangement 1 through n also needs
    // to get shown.
    do
    {
        for (unsigned short element : vec)
        {
            fisierOUT << element << " ";
        }
        fisierOUT << "\n";
    } while (std::next_permutation(vec.begin(), vec.end()));
    fisierOUT.close();
    return 0;
}

*/
