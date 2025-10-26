#include <iostream>
using namespace std;
using ULL = unsigned long long;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, distressed = 0, nr;
    ULL rem;
    char action;

    cin >> n >> rem;

    while (n--)
    {
        cin >> action >> nr;
        switch (action)
        {
        case '+':
            rem += nr;
            break;

        default:
            if (rem >= nr)
            {
                rem -= nr;
            }
            else
            {
                ++distressed;
            }
        }
    }

    cout << rem << " " << distressed;
}