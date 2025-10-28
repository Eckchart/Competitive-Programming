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


class EllysRoomAssignmentsDiv1
{
public:
    double getAverage(vector<string> ratings)
    {
        vector<int> all_ratings;
        string cur_nr_str;
        for (const string &partial_ratings : ratings)
        {
            for (const char chr : partial_ratings)
            {
                switch (chr)
                {
                case ' ':
                    all_ratings.emplace_back(stoi(cur_nr_str));
                    cur_nr_str.clear();

                    break;

                default:
                    /* assert(isdigit(chr)); */
                    cur_nr_str += chr;
                }
            }
        }
        /* assert(!cur_nr_str.empty()); */
        all_ratings.emplace_back(stoi(cur_nr_str));
        const int ellys_rating = all_ratings.front();
        sort(begin(all_ratings), end(all_ratings), greater<int>());

        const int N = all_ratings.size(), R = (N + 19) / 20, rem = N % R, T = N / R;
        double res{ellys_rating};
        if (rem)
        {
            bool found_elly_in_rem{false};
            for (int i = N - 1, cnt{rem}; cnt-- && !found_elly_in_rem; --i)
            {
                if (all_ratings[i] == ellys_rating)
                {
                    found_elly_in_rem = true;
                }
            }

            const int iterate_without_rem_nrs{N - rem};
            if (found_elly_in_rem)
            {
                for (int i = 0, cur_num{}; i < iterate_without_rem_nrs; ++i)
                {
                    cur_num += all_ratings[i];
                    
                    if (i % R == R - 1)
                    {
                        res += (double)cur_num / R;

                        cur_num = 0;
                    }
                }

                res /= T + 1;
            }
            else
            {
                // The probability that Elly's room will have 'T + 1' participants (instead of
                // 'T' participants, thus the name 'prob_*extra*').
                const double prob_extra = (double)rem / R;

                // ex1 - expected value when Elly's room has 'T' participants;
                double ex1{ellys_rating};
                int i, cur_num;
                bool found_ellys_rating{false};
                for (i = cur_num = 0; i < iterate_without_rem_nrs; ++i)
                {
                    if (all_ratings[i] == ellys_rating)
                    {
                        found_ellys_rating = true;
                    }
                    cur_num += all_ratings[i];

                    if (i % R == R - 1)
                    {
                        if (found_ellys_rating)
                        {
                            found_ellys_rating = false;
                        }
                        else
                        {
                            ex1 += (double)cur_num / R;
                        }

                        cur_num = 0;
                    }
                }
                // ex2 - expected value when Elly's room has 'T + 1' participants.
                double ex2 = ex1;
                for ( ; i < N; ++i)
                {
                    cur_num += all_ratings[i];

                    if (i % R == rem - 1)
                    {
                        /* assert(i == N - 1); */
                        ex2 += (double)cur_num / rem;

                        cur_num = 0;
                    }
                }
                ex1 /= T;
                ex2 /= T + 1;

                res = ex1 * (1 - prob_extra) + ex2 * prob_extra;
            }
        }
        else
        {
            bool found_ellys_rating{false};
            for (int i = 0, cur_num{}; i < N; ++i)
            {
                if (all_ratings[i] == ellys_rating)
                {
                    found_ellys_rating = true;
                }
                cur_num += all_ratings[i];
                
                if (i % R == R - 1)
                {
                    if (found_ellys_rating)
                    {
                        found_ellys_rating = false;
                    }
                    else
                    {
                        res += (double)cur_num / R;
                    }

                    cur_num = 0;
                }
            }

            res /= T;
        }

        return res;
    }
};
