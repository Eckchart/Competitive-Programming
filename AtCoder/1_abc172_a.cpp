#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int a;
    cin >> a;

    cout << a * (1 + a + a * a);
}
