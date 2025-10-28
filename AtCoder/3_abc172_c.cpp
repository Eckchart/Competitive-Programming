#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
const int MAX_M = 2e5;
int N, M, K;
vector<int> books_A, books_B;
LL pref_sum_B[MAX_M + 1];


int main()
{
    cin.sync_with_stdio(0);

    cin >> N >> M >> K;

    for (int i = 0; i < N; ++i)
    {
        int book_A;
        cin >> book_A;

        books_A.emplace_back(book_A);
    }
    for (int i = 0; i < M; ++i)
    {
        int book_B;
        cin >> book_B;

        books_B.emplace_back(book_B);
        if (i == 0)
        {
            pref_sum_B[i] = book_B;
        }
        else
        {
            pref_sum_B[i] = pref_sum_B[i - 1] + book_B;
        }
    }

    LL cur_pref_sum_A = 0;
    int res_nr_books = 0;
    for (int i = 0; ; ++i)
    {
        res_nr_books = max(res_nr_books, i + int(upper_bound(pref_sum_B, pref_sum_B + M, K - cur_pref_sum_A) - pref_sum_B));
        if (i == N || cur_pref_sum_A + books_A[i] > K)
        {
            break;
        }
        cur_pref_sum_A += books_A[i];
    }

    cout << res_nr_books;
}
