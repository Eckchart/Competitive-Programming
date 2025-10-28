#include <iostream>
#include <vector>
using namespace std;
vector<int> chimps_heights;
unsigned N;


void binary_search(const int &Luchu_height)
{
    unsigned left = 0, right = N - 1, mid;
    if (Luchu_height <= chimps_heights[0])
    {
        cout << "X ";
    }
    else
    {
        while (left <= right)
        {
            mid = (left + right) / 2;

            if (chimps_heights[mid] < Luchu_height)
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
        cout << chimps_heights[right] << " ";
    }
    
    if (Luchu_height >= chimps_heights[N - 1])
    {
        cout << "X\n";
    }
    else
    {
        left = 0, right = N - 1;
        while (left <= right)
        {
            mid = (left + right) / 2;

            if (chimps_heights[mid] > Luchu_height)
            {
                right = mid - 1;
            }
            else
            {
                left = mid + 1;
            }
        }
        cout << chimps_heights[left] << "\n";
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;
    for (unsigned i = 0; i < N; ++i)
    {
        int chimp_height;
        cin >> chimp_height;

        chimps_heights.emplace_back(chimp_height);
    }

    short Q;
    cin >> Q;
    for (short i = 0; i < Q; ++i)
    {
        int Luchu_height;
        cin >> Luchu_height;

        binary_search(Luchu_height);
    }
}
