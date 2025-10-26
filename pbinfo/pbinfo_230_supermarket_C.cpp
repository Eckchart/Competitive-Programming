#include <fstream>
#include <queue>
#include <algorithm>
#include <utility>
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
UL N, option, x;
// queue_of[i] = 0, if i isn't in any queue,
// queue_of[i] = 1, if i is in the 1st queue,
// queue_of[i] = 2, if i is in the 2nd queue.
US queue_of[1000001];
// time_elem -> i.e. index of element (when it was
// added into the queue etc.)
L time_elem[1000001];
std::queue<std::pair<L, L>> Q1, Q2;


int main()
{
    std::ifstream fisierIN("supermarket.in");
    fisierIN >> N;
    std::ofstream fisierOUT("supermarket.out");
    /* del_elems1 -> number of deleted elements in the first queue,
     * that is, the number of elements (that are still) in the first queue
     * which have their corresponding 'time_elem' value -1; in other words,
     * let x1, x2, x3 .. xk be the elements of Q1; then del_elems1 is the  
     * number of elements of *Q1* such that time_elem[xi] = -1, for every
     * 1 <= i <= k. Similar description for del_elems2.
     * If we were not to do this, we'd have problems when adding elements
     * into the queue, since it would seem we have more elements in a queue
     * than we actually have.
     */
    UL del_elems1 = 0, del_elems2 = 0;
    for (UL i = 0; i < N; ++i)
    {
        fisierIN >> option;
        if (option >= 3)
        {
            fisierIN >> x;
        }
        switch (option)
        {
        case 1:
            if (Q1.empty())
            {
                fisierOUT << "-1\n";
            }
            else
            {
                // first condition needed for input cases like:
                /* 15
                 * 1
                 * 2 
                 * 1
                 * 2
                 * 3 12
                 * 3 1101
                 * 3 15555
                 * 1
                 * 2
                 * 2
                 * 3 45
                 * 4 15555
                 * 1
                 * 2
                 * 3 12
                 */ 
                while (!Q1.empty() && Q1.front().second != time_elem[Q1.front().first])
                {
                    Q1.pop();
                    --del_elems1;
                }
                if (Q1.empty())
                {
                    fisierOUT << "-1\n";
                    continue;
                }
                fisierOUT << Q1.front().first << "\n";
                queue_of[Q1.front().first] = 0;
                Q1.pop();
            }
            break;
        case 2:
            if (Q2.empty())
            {
                fisierOUT << "-1\n";
            }
            else
            {
                while (!Q2.empty() && Q2.front().second != time_elem[Q2.front().first])
                {
                    Q2.pop();
                    --del_elems2;
                }
                if (Q2.empty())
                {
                    fisierOUT << "-1\n";
                    continue;
                }
                fisierOUT << Q2.front().first << "\n";
                queue_of[Q2.front().first] = 0;
                Q2.pop();
            }
            break;
        case 3:
            if (Q1.size() - del_elems1 <= Q2.size() - del_elems2)
            {
                Q1.push({x, i});
                queue_of[x] = 1;
                fisierOUT << "1\n";
            }
            else
            {
                Q2.push({x, i});
                queue_of[x] = 2;
                fisierOUT << "2\n";
            }
            time_elem[x] = i;
            break;
        default:  // i.e. option = 4
            if (queue_of[x] == 1)
            {
                ++del_elems1;
            }
            else
            {
                ++del_elems2;
            }
            time_elem[x] = -1;
            queue_of[x] = 0;
        }
    }
}


// ID: #2895.