#include <iostream>
#include <math.h>
using namespace std;
const int const_size = 8;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int nr_rows, nr_cols;
    bool is_white;

    while (true)
    {
        cin >> nr_rows >> nr_cols >> is_white;

        if (nr_rows == 0)
        {
            return 0;
        }

        int first_part = (floor((nr_rows - const_size) / 2.0) + 1) * (floor((nr_cols - !is_white - const_size) / 2.0) + 1);
        int second_part = (floor((nr_rows - 1 - const_size) / 2.0) + 1) * (floor((nr_cols - is_white - const_size) / 2.0) + 1);

        cout << first_part + second_part << "\n";
    }
}
