#include <iostream>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
    int aux = k;
    string init_pass, end_pass;

    for (char chr = 'a'; aux--; ++chr)
    {
        init_pass += chr;
    }
    end_pass = init_pass;
    for (int index = 0; end_pass.size() != n; index = (index + 1) % k)
    {
        end_pass += init_pass[index];
    }
    
    cout << end_pass;
}