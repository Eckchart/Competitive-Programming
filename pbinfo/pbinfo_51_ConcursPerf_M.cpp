#include <iostream>
using namespace std;
/* 1 <= T <= N <= 500;
 * 1 <= P <= pow(10, 8);
 * 1 <= number of participants that resolve a problem <= P;
 * i = the first, or second or so on problem,
 * depending at what integer in a list of 'N' integers
 * you are (if you're at the first, then i = 1,
 * if you're at the second, then i = 2 and so on).
 */
unsigned long long int T, N, P;

int main()
{
    cin >> T;
    unsigned long long int q;  // For reading 'N' integers.
    unsigned long long int number_of_easy_problems = 0, number_of_difficult_problems = 0;
    while (T > 0)
    {
        cin >> N >> P;
        while (N > 0)
        {
            cin >> q;
            if (q <= P/10) number_of_difficult_problems += 1;
            if (q >= P/2) number_of_easy_problems += 1;
            N -= 1;
        }
        if (number_of_easy_problems == 1 && number_of_difficult_problems == 2) cout << "da" << endl;
        else cout << "nu" << endl;
        // Resetting for the next (possible or not) loops.
        number_of_easy_problems = 0, number_of_difficult_problems = 0;
        T -= 1;
    }
    return 0;
}


// ID: #2279.

// aaaaaahh so dumb.

