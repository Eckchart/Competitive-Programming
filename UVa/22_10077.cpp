#include <iostream>
#include <string>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int m, n;

    while (cin >> m >> n && (m != 1 || n != 1))
    {
                          /* BINARY SEARCH */

        // Q.first = numerator, Q.second = denominator, for Q in {left, right}.
        pair<int, int> left = {0, 1}, right = {1, 0}, mediant;
        string str;

        while (true)
        {
            mediant = {left.first + right.first, left.second + right.second};

            if (mediant.first == m && mediant.second == n)
            {
                cout << str << "\n";
                break;
            }
            // (the condition actually just checks if the fraction
            // 'mediant' is < than the fraction m / n).
            // Fraction m / n is in the interval (mediant, right);
            if (mediant.first * n < mediant.second * m)
            {
                str += "R";
                left = mediant;
            }
            // Fraction m / n is in the interval (left, mediant);
            else
            {
                str += "L";
                right = mediant;
            }
        }
    }
}

// Also see https://cp-algorithms.com/others/stern_brocot_tree_farey_sequences.html and
// https://en.wikipedia.org/wiki/Stern%E2%80%93Brocot_tree (especially the 'Mediants and
// binary search' section).
