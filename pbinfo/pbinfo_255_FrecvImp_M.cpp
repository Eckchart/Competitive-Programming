#include <iostream>
#include <fstream>
/* 1 <= n <= 1.000.000;
 * 1 <= val <= 9.223.372.036.854.775.807.
 */
unsigned long n;
// unsigned long type is only in the range [0, 2^32 - 1]
unsigned long long val;
unsigned long long mask = (1 << 64) - 1;
unsigned long long zero_pos = 0;

int main()
{
    std::ifstream fisierIN("frecvimp.in");
    fisierIN >> n;
    for (unsigned long j = 1; j <= n; ++j)
    {
        fisierIN >> val;
        
        if ((val & (val - 1)) == 0)
        {
            mask ^= val;
        }
    }

    std::cout << mask << "\n";
    std::ofstream fisierOUT("frecvimp.out");
    // Note: you actually don't need the comma at the end,
    // although if you put any statement after it, it will execute as
    // if it were in the 'for' block (this would include 
    // the 'fisierOUT << (1ULL << zero_pos)' line, which would therefore
    // result in getting 0 points).
    for (zero_pos = 0; (mask & 1) != 0; mask >>= 1, ++zero_pos);
    fisierOUT << (1ULL << zero_pos);
}


// ID: #2714.