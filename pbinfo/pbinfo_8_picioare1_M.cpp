#include <iostream>
using namespace std;
long long int C, P;  // 0 < C, P < pow(10, 9)

int main()
{
    cin >> C >> P;
    long long int O = (P - 2*C)/2;
    long long int G = C - O;
    cout << G << " ";
    cout << O;
    return 0;
}


// ID: #176.
