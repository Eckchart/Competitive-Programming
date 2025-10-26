#include <fstream>
using namespace std;
/* 1 <= P < N <= 100.000;
 * K <= P.
 */
unsigned long int N, P, K, k, p = 0;
char q[100000];  // 'q' represents the given string.
/* This vector will contain the indexes of the 'c' character.
 * For example, the first element in this vector will be
 * the first index in the given string that has the character 'c'.
 */
unsigned long int positions[100000];

int main()
{
    ifstream fisierIN("concert_rock.in");
    fisierIN >> N >> P >> K >> q;
    fisierIN.close();
    // Getting the indexes of the character 'c'.
    for (k = 0; k < N; ++k)
        if (q[k] == 'c')
        {
            positions[p] = k;
            ++p;  // 'p' - the TOTAL number of dry chairs.
        }
    ofstream fisierOUT("concert_rock.out");
    /* If all friends accept to sit on a wet chair, the answer is
     * obviously the total number of friends. If there is only one
     * friend who accepts to sit only on a dry chair, then the answer
     * is still the total number of friends, since we are sure to be
     * given AT LEAST a dry chair; because the rest of friends accepts
     * sitting on a wet chair, the position of the dry chair doesn't matter.
     */
    if (P - K < 2)
        fisierOUT << P;
    else
    {
        /* Variables representing the CURRENT distance we've calculated
         * and the smallest distance we have obtained so far.
         */
        unsigned long int current_distance, smallest_distance = 0;
        // Counters; it's '- 1' for 'j' because arrays start at 0.
        unsigned long int i = 0, j = P - K - 1;
        /* We use '<' and not '<=' because 'p' is the LENGTH
         * of the 'positions' vector, and NOT the last INDEX.
         */
        for (; j < p; ++j, ++i)
        {
            // '+ 1' because the first chair gets taken into account, too.
            current_distance = 1 + positions[j] - positions[i];
            /* The first time, 'smallest_distance'
             * gets to be equal to 'current_distance'.
             */
            if (current_distance < smallest_distance || smallest_distance == 0)
                smallest_distance = current_distance;
        }
        if (smallest_distance < P)
            smallest_distance = P;
        fisierOUT << smallest_distance;
    }
    fisierOUT.close();
    return 0;
}


// ID: #2391.