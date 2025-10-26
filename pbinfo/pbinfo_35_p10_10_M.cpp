 /* Basically, what this program does is that it counts the number of zeroes of n
  * and multiplies that number by k, for which it is not hard to see that the result gives us
  * the final number of zeroes of n to the power of k; the number '1' also, is
  * displayed before the zeroes, so in the end, we will get a number that is a
  * power of 10.
  */

#include <iostream>
using namespace std;

int main()
{
    /* 1 <= n <= pow(10, 9);
    * n is ALWAYS a power of 10;
    * 0 <= k <= 1.000.
    */
    int n, k, num_of_zeroes_of_n = 0;
    cin >> n >> k;
    cout << 1;
    while (n != 1)
    {
        num_of_zeroes_of_n++;
        n /= 10;
    }
    for (int i = 1; i <= k * num_of_zeroes_of_n; i++) cout << 0;
    return 0;
}


// ID: #2222.