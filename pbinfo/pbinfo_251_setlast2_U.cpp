#include <iostream>
int n;  // -32.768 <= n <= 32.767

int main()
{
    std::cin >> n;
    // least significant bit (i.e., in our case,
    // the right-most)
    // n |= 1;
    // second least significant bit (i.e., in our case,
    // the second last one, from left to right)
    // n |= 2;
    
    // In fact, we can "combine" the two above to do just
    n |= 3;
    // Since we basically have to do n | 1 | 2, we can, instead,
    // from the properties of the 'or' operation, do n | (1 | 2),
    // which is n | 3.
    std::cout << n;
}


// ID: #2589.
