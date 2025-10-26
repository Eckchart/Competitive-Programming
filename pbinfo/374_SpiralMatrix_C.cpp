#include <fstream>
using namespace std;
using LL = long long;
LL n;
LL max_nr1, min_nr2;


inline bool is_in_vicinity(const LL nr, const LL square, const LL nr_searched)
{
    return nr <= nr_searched && nr_searched < nr + 4LL * (n - (2 * square - 1));
}


void Solve(const LL nr_searched)
{
    pair<int, int> nr_searched_pos;
    LL left = 1, right = (n + 1) / 2, nr;
    int mid;

    while (true)
    {
        mid = (left + right) / 2;

        // See problem's first 90p solution (with binary search)
        // for this formula; Also this (would've been pretty much
        // a waste of time to work it all out myself...):
        // https://www.wolframalpha.com/input/?i=sum+%7B4+*+%28n+-+%282+*+%28i+-+1%29+-+1%29%29%7D%2C+i+%3D+2...q
        // It *does* work without '4LL', but I'm leaving them with it
        // just to be safe.
        nr = 1LL + 4LL * (mid - 1) * (n - mid + 1);
        if (is_in_vicinity(nr, mid, nr_searched))
        {
            break;
        }

        if (nr < nr_searched)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

FIND_POS:
    pair<LL, LL> part1 = {nr, nr + n - (2 * mid - 1)};
    pair<LL, LL> part2 = {part1.second, part1.second + n - (2 * mid - 1)};
    pair<LL, LL> part3 = {part2.second, part2.second + n - (2 * mid - 1)};
    pair<LL, LL> part4 = {part3.second, part3.second + n - (2 * mid - 1)};

    if (part1.first <= nr_searched && nr_searched <= part1.second)
    {
        nr_searched_pos.first = mid;
        nr_searched_pos.second = mid + nr_searched - part1.first;
    }
    else if (part2.first <= nr_searched && nr_searched <= part2.second)
    {
        nr_searched_pos.first = mid + nr_searched - part2.first;
        nr_searched_pos.second = mid + part2.first - part1.first;
    }
    else if (part3.first <= nr_searched && nr_searched <= part3.second)
    {
        nr_searched_pos.first = mid + part3.second - part3.first;
        nr_searched_pos.second = mid + part3.second - nr_searched;
    }
    else
    {
        nr_searched_pos.first = mid + part4.second - nr_searched;
        nr_searched_pos.second = mid;
    }
    
    static ofstream fout("spiralmatrix.out");
    fout << nr_searched_pos.first << " " << nr_searched_pos.second << "\n";
}


int main()
{
    ifstream fin("spiralmatrix.in");

    fin >> n;
    max_nr1 = (n * n) / 2;
    min_nr2 = max_nr1 + 1 + n % 2;
    
    Solve(max_nr1);
    Solve(min_nr2);
}


// ID: #3442.
