#include <iostream>
#include <algorithm>
using namespace std;
unsigned int n;  // 100 <= n <= 999

int main()
{
    cin >> n;
    unsigned int a = n/100;
    unsigned int b = (n%100)/10;
    unsigned int c = n%10;
    if ((min({a, b, c}) == a && max({a, b, c}) == c) || (max({a, b, c}) == a && min({a, b, c}) == c)) cout << b;
    else if ((min({a, b, c}) == b && max({a, b, c,}) == a) || (max({a, b, c}) == b && min({a, b, c,}) == a)) cout << c;
    else (cout << a);
    return 0;
}


// ID: #447.
