#include <iostream>
using namespace std;
short int P;  // 1 <= P <= 9
long long int K;  // 2 <= K <= pow(10, 9)

int main()
{
    cin >> P >> K;
    if (K % 2 == 1) cout << P + ((K-1)/2)*10 + ((K-1)/2)*20;
    else if (K % 2 == 0) cout << P + ((K-1)/2)*10 + 10 + ((K-1)/2)*20;
    return 0;
}


// ID: #1464.
