#include <fstream>
#include <ios>
using US = unsigned short;
US N, len_arr;
US arr[10000];
US pos;
bool ok = true;


void C();


void B()
{
    if (pos >= len_arr || arr[pos] == 3)
    {
        ok = false;
        return;
    }
    
    if (arr[pos] == 1 && arr[pos + 2] == 3)
    {
        pos += 4;
        C();
    }
    else if (arr[pos] == 2)
    {
        ++pos;
        B();
    }
    else
    {
        ok = false;
        return;
    }
}


void C()
{
    if (pos >= len_arr || arr[pos] == 2)
    {
        return;
    }
    if (arr[pos] == 1)
    {
        if (arr[pos + 1] == 2)
        {
            pos += 2;
            return;
        }
        else
        {
            ok = false;
            return;
        }
        
    }

    ++pos;
    B();
    ++pos;
    C();
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("perle.in");
    std::ofstream fisierOUT("perle.out");
    fisierIN.tie(NULL);
    fisierOUT.tie(NULL);

    fisierIN >> N;
    for (US i = 0; i < N; ++i)
    {
        fisierIN >> len_arr;
        for (US j = 0; j < len_arr; ++j)
        {
            fisierIN >> arr[j];
        }

        // CHOOSE A
        if (len_arr == 1 || (arr[1] == 2 && len_arr == 3))
        {
            fisierOUT << "1\n";
            continue;
        }

        // CHOOSE B
        if (arr[0] == 1 && arr[2] == 3)
        {
            pos += 4;
            C();
        }
        // CHOOSE B
        else if (arr[0] == 2)
        {
            ++pos;
            B();
        }
        // CHOOSE C
        else
        {
            ++pos;
            B();
            ++pos;
            C();
        }
        
        fisierOUT << (pos == len_arr - 1 && ok) << "\n";
        ok = true;
        pos = 0;
    }
}


/*
 * A -> 1 | 2 | 3
 * B -> 2B | 1A3AC
 * C -> 2 | 3BC | 12A
 */


// done
