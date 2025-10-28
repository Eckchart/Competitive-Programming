#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


std::string bin2(unsigned long q)
{
    std::string final_str = "";
    while (q != 0)
    {
        final_str += std::to_string(q % 2);
        q /= 2;
    }
    reverse(begin(final_str), end(final_str));
    return final_str;
}


int main()
{
    cout << bin2(12);
}