#include <fstream>
#include <ios>
#include <string>
#include <utility>
using US = unsigned short;
using I = int;
using UL = unsigned long;
US n;
UL res_beg, max_len = 1, len_seq;
std::string seq;
char A[501][501];


void get_seq()
{
    // bottom left, top right
    std::pair<US, US> bl = {n, 1}, tr = {1, n};
    // top left, bottom right
    US tl = 1, br = n;

    for (US i = 0; i < n / 2; ++i)
    {
        for (US j = tl; j < tr.second; ++j)
        {
            seq += A[tl][j];
        }

        for (US i = tr.first; i < br; ++i)
        {
            seq += A[i][tr.second];
        }

        for (US j = br; j > bl.second; --j)
        {
            seq += A[br][j];
        }

        for (US i = bl.first; i > tl; --i)
        {
            seq += A[i][bl.second];
        }

        // update corners
        ++tl;
        ++tr.first;
        --tr.second;
        --br;
        --bl.first;
        ++bl.second;
    }
}


// LPS -> longest palindromic substring
// O(n^2) time, O(1) space.
void LPS(std::string& seq)
{
    I left, right;
    // default value in the case that the maximum-length
    // palindrome is just of length 1.
    res_beg = len_seq - 1;
    
    // One-by-one, consider every character as center point
    // of *even* *and* *odd*-length palindromes.
    for (UL i = 1; i < len_seq; ++i)
    {
        // longest even-length palindrome with
        // center points i - 1 and i.
        left = i - 1;
        right = i;
        while (left >= 0 && right < len_seq && seq[left] == seq[right])
        {
            // '>=' and not '>' because we need the *last* maximum
            // palindromic substring.
            if (right - left + 1 >= max_len)
            {
                res_beg = left;
                max_len = right - left + 1;
            }
            ++right;
            --left;
        }

        // longest odd-length palindrome with center point i.
        left = i - 1;
        right = i + 1;
        while (left >= 0 && right < len_seq && seq[left] == seq[right])
        {
            // '>=' and not '>' because we need the *last* maximum
            // palindromic substring.
            if (right - left + 1 >= max_len)
            {
                res_beg = left;
                max_len = right - left + 1;
            }
            ++right;
            --left;
        }
    }
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("caroiaj.in");
    fisierIN.tie(NULL);

    fisierIN >> n;
    len_seq = n * n;
    for (US i = 1; i <= n; ++i)
    {
        fisierIN >> A[i] + 1;
    }

    get_seq();
    if (n % 2 != 0)
    {
        seq += A[(n / 2) + 1][(n / 2) + 1];
    }
    LPS(seq);

    std::ofstream fisierOUT("caroiaj.out");
    fisierOUT.tie(NULL);
    fisierOUT << seq.substr(res_beg, max_len);
}


// Note: the solution with O(n^2) time + space complexity doesn't work,
// since the length of the string (i.e. n) can be at most 250.000, and
// squaring that results in needing 250.000^2 bytes of memory that we
// don't have; the solution with O(n^2) time and O(1) space complexity
// does work, though...

// Note2: the solution with O(n^2) time and O(1) space complexity requires us to,
// in the case that the palindrome of max. length has length 1, "get" it "manually",
// i.e. the algorithm doesn't do anything if the max. length of the palindrome is 1,
// which is why we initialise max_len with 1!


// ID: #3374.