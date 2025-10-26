#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int nr_students, k, l, r, total_points, sk;
    cin >> nr_students >> k >> l >> r >> total_points >> sk;

    vector<int> students(nr_students);
    int max_surplus = r * k - sk, rem_max_surplus = (r * k - sk) % k;

    for (int i = k - 1; ~i; --i)
    {
        students[i] = r - max_surplus / k;

        if (i >= k - rem_max_surplus)
        {
            --students[i];
        }
    }

    int range = nr_students - k;
    int to_add = (total_points - sk) - l * range, rem_to_add;
    // If the range is 0, we have already computed every student's point in the above 'for'.
    if (range != 0)
    {
        rem_to_add = (total_points - sk) % range;
    }

    for (int i = k; i < nr_students; ++i)
    {
        students[i] = l + to_add / range;

        if (i < k + rem_to_add)
        {
            ++students[i];
        }
    }

    for (const int &student_point : students)
    {
        cout << student_point << " ";
    }
}