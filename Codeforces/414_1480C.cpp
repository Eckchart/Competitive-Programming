#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> arr(n + 1);

    auto query = [&](const int pos) -> void
    {
        /* You could also do:
         * 'cout << "? " << pos << "\n";
         * cout.flush();'
         * or
         * 'cout << "? " << pos << "\n" << flush;'
         * but in any case, it seems that you also have to print a newline ('\n')
         * after each query, so using 'endl' is thus just perfect for this.
         */
        cout << "? " << pos << endl;
        cin >> arr[pos];
    };

    int left = 1, right = n, mid;
    while (left < right)
    {
        mid = (left + right) / 2;

        query(mid);
            /* assert(mid != n); */ 
        query(mid + 1);
        if (arr[mid] < arr[mid + 1])
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
    }

        /* assert(left == right); */
    cout << "! " << left << endl;
}


// Explanation for why, when left == right, the element at position 'left' (or
// at position 'right') will be a local minimum:
// https://codeforces.com/blog/entry/87598?#comment-759383.
