#include <iostream>
using namespace std;
unsigned int n, m;  // 10 <= n, m <= 99

int main()
{
    cin >> n >> m;
    unsigned int a = n/10;  // 1 <= a <= 9
    unsigned int b = n%10;  // 1 <= b <= 9
    unsigned int c = m/10;  // 1 <= c <= 9
    unsigned int d = m%10;  // 1 <= d <= 9
    if (a == c || a == d || b == c || b == d || d == a || d == b || c == a || c == b) cout << "da";
    else (cout << "nu");
    return 0;
}


// ID: #1308.
