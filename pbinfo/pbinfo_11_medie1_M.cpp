#include <iostream>
#include <iomanip>
#include <math.h>
using namespace std;
float x, y, z;  // 0 < x, y, z <= 10

int main()
{
    cin >> x >> y >> z;
    float s = floor(((x + y + z) / 3) * 100) / 100;
    cout << setprecision(2) << fixed << s;
    return 0;
}


// ID: #173.