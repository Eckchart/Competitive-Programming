#include <fstream>
#include <vector>
#include <unordered_map>
#include <stack>
using namespace std;
using LL = long long;
const int MAX_SIZE = 1e5;
// the elements of the array ('floors') are always *DISTINCT*, by the way;
// 'no_rest_beauty' -> sum of the coefficients of all the elements
// where no element is considered to be a restaurant.
int N, floors[MAX_SIZE];
// first_stop[i].first = the S (as in the problem's description) of element i;
// first_stop[i].second = the D (as in the problem's description) of element i;
// sec_stop[i].first = the S2 (as in the problem's indications) of element i;
// sec_stop[i].second = the D2 (as in the problem's indications) of element i.
unordered_map<int, pair<int, int>> first_stop, sec_stop;
// first_stops_of[i].first -> vector (/list etc.) of indices of
// elements which have the element with index 'i - 1' as their S;
// first_stops_of[i].second -> vector (/list etc.) of indices of
// elements which have the element with index 'i + 1' as their D.
unordered_map<int, pair<vector<int>, vector<int>>> first_stops_of;
// s1 -> indices of elements for which we have yet to have found their S and D
// (their S2 and D2 also, mostly, but its primary function is to
// just find the current element's S and D);
// s2 -> indices of elements for which we *have* found their S and D,
// and are now only looking for their S2 and D2.
stack<int> s1, s2, temp;


int main()
{
    ifstream fin("turnuri.in");

    fin >> N;
    first_stop.reserve(4 * N);
    sec_stop.reserve(4 * N);
    first_stops_of.reserve(4 * N);
    first_stop.max_load_factor(0.25);
    sec_stop.max_load_factor(0.25);
    first_stops_of.max_load_factor(0.25);
    
    for (int i = 0; i < N; ++i)
    {
        fin >> floors[i];

        if (!s1.empty())
        {
            while (!s2.empty() && floors[i] > floors[s2.top()])
            {
                sec_stop[s2.top()].second = i - 1;  // D2
                s2.pop();
            }
            
            while (!s1.empty() && floors[i] > floors[s1.top()])
            {
                first_stop[s1.top()].second = i - 1;  // D
                first_stops_of[i - 1].second.emplace_back(s1.top());

                while (!s2.empty() && floors[s1.top()] > floors[s2.top()])
                {
                    temp.emplace(s2.top());
                    s2.pop();
                }
                s2.emplace(s1.top());

                s1.pop();
            }

            if (s1.size() >= 1)
            {
                first_stop[i].first = s1.top() + 1;  // S
                first_stops_of[s1.top() + 1].first.emplace_back(i);
            }

            // get smallest element (of s2) strictly higher than i
            while (!s2.empty() && floors[i] > floors[s2.top()])
            {
                temp.emplace(s2.top());
                s2.pop();
            }

            // obviously, by this point, if s2 is not empty, then its top element is guaranteed to
            // be higher than i, and also, obviously too, the smallest such element.
            if (!s2.empty() && s1.size() > 1)
            {
                int aux = s1.top();
                s1.pop();

                // if s1.top() is closer to i than s2.top(),
                // sec_stop[i].first = s1.top() + 1, else s2.top() + 1.
                sec_stop[i].first = s1.top() > s2.top() ? s1.top() + 1 : s2.top() + 1;  // S2
                s1.emplace(aux);
            }
            else if (!s2.empty())
            {
                sec_stop[i].first = s2.top() + 1;
            }
            else if (s1.size() > 1)
            {
                // Getting second-to-last element of s1 here (which
                // is why we check that its size is > 1).
                int aux = s1.top();
                s1.pop();

                sec_stop[i].first = s1.top() + 1;  // S2

                s1.emplace(aux);
            }
            // i is higher than all elements between 0 and i - 1 (inclusive)
            else if (s1.empty())
            {
                first_stop[i].first = 0;  // S
                first_stops_of[0].first.emplace_back(i);
                sec_stop[i].first = -1;  // S2
            }

            // put the elements back
            while (!temp.empty())
            {
                s2.emplace(temp.top());
                temp.pop();
            }

            s1.emplace(i);
        }
        else
        {
            s1.emplace(i);
            first_stop[i].first = 0;  // S
            sec_stop[i].first = -1;  // S2
            first_stops_of[0].first.emplace_back(i);
        }
    }

    while (!s2.empty())
    {
        sec_stop[s2.top()].second = N - 1;  // D2

        s2.pop();
    }

    while (!s1.empty())
    {
        // We get here iff s1.top() > N - 1
        first_stop[s1.top()].second = N - 1;  // D
        sec_stop[s1.top()].second = N;  // D2
        // N - 1 is D for s1.top()
        first_stops_of[N - 1].second.emplace_back(s1.top());

        s1.pop();
    }

    // By this point, every element should have its own S, D, S2, D2.
    LL no_rest_beauty = N;
    for (int i = 0; i < N; ++i)
    {
        // The towers *themselves* are counted separately (we initialised 'no_rest_beauty' with 'N').
        no_rest_beauty += first_stop.at(i).second - first_stop.at(i).first;
    }

    ofstream fout("turnuri.out");
    for (int i = 0; i < N; ++i)
    {
        // (Talking about 'offset') 'i' becomes the restaurant, so the total beauty decreases by the
        // beauty of 'i' minus 1, since the restaurant still has itself (as a floor or whatever).
        // (talking about 'has_i_as_S_D') we search for elements for which the current 'i' is
        // their D or S; since the current 'i' is taken to be/mean the current restaurant, for each
        // element which had 'i' as its S and/or D (let's call one such element 'x'), we instead consider
        // their new S and/or D as their S2 and/or D2, and add to the (final) sum the number of elements in
        // the interval [D2, D) and/or (S, S2], respectively, or, in another words, the number elements of
        // the given sequence such that the elements are strictly lower than x, *OR* the element is the first
        // element in the given sequence which is strictly (since there are no duplicates) greater than x,
        // which means we can "bypass" the "first" "condition" if the element we've found which is strictly
        // greater than x is the *FIRST* such element ('first element' as in the first going from x to left,
        // or from x to right (depending on whether we're dealing with x's S or D)).
        LL offset = first_stop.at(i).second - first_stop.at(i).first, has_i_as_S_D = 0;

        for (const int &elem_has_i_as_S : first_stops_of[i + 1].first)
        {
            //                                    S              -          S2
            has_i_as_S_D += first_stop.at(elem_has_i_as_S).first - sec_stop.at(elem_has_i_as_S).first;
        }

        if (i != 0)
        {
            for (const int &elem_has_i_as_D : first_stops_of[i - 1].second)
            {
                //                                  D2              -            D
                has_i_as_S_D += sec_stop.at(elem_has_i_as_D).second - first_stop.at(elem_has_i_as_D).second;
            }
        }

        fout << no_rest_beauty - offset + has_i_as_S_D << "\n";
    }
}


// Note: output *can* surpass 2^31 - 1, so you need at least an unsigned long;
// example for which this happens is the current input of turnuri.in, or tests
// 12 and 15 of pbinfo.
// Idea/Note: maybe when using operator [] on an std::vector, actually use .at()
// since that throws an exception if you're checking a position that is not within
// the vector's bounds, while for the former, if you're checking a position that
// it's not within the vector's bounds, it's U.B. .

// Also, it doesn't give ((seemingly?) random) segfaults anymore, so that's cool.


// ID: #2437.