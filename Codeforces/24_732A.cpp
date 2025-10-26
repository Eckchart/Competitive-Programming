#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int k, r, nr_shovels = 1;
    cin >> k >> r;
    k %= 10;
    int aux = k;
    
    while (k != 0 && k != r)
    {
        k = (aux + k) % 10;
        ++nr_shovels;
    }   

    cout << nr_shovels;
}
