#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    int A_sum = 0, G_sum = 0;
    while (n--)
    {
        int A, G;
        cin >> A >> G;

        if (abs(A_sum + A - G_sum) < abs(A_sum - (G_sum + G)))
        {
            cout << "A";
            A_sum += A;
        }
        else
        {
            cout << "G";
            G_sum += G;
        }
    }
}