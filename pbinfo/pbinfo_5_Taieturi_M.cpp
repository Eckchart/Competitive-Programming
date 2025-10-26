#include <iostream>
using namespace std;
long long int N, M;  // 1 <= N, M <= pow(10, 6)

int main()
{
    cin >> N;
    cin >> M;
    long long int S = N*(M-1) + N - 1;
    cout << S;
    return 0;
}


// ID: #2617.
