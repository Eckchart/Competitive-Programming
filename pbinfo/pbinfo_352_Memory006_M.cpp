#include <fstream>
#include <queue>
#include <cmath>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
using ULL = unsigned long long;
US cur_exp, aux;
UL n, k, i, j, nr_seqs;
ULL nr;
queue<US> pows;


inline bool is_pow_of_2(const ULL &nr)
{
    return (nr & (nr - 1)) == 0;
}


inline US get_two_pow(const ULL &nr)
{
    return log2(nr);
}


int main()
{
    ifstream fin("memory006.in");

    fin >> n >> k;
    for (i = 0; i < n; ++i)
    {
        fin >> nr;
        if (is_pow_of_2(nr))
        {
            aux = get_two_pow(nr);

            pows.push(aux);
            cur_exp += aux;
            if (cur_exp >= k)
            {
                // adding '|| aux == k' (i.e. either cur_exp == k or aux == k)
                // doesn't work for input like:
                /* 3 5
                 * 2 4 32
                 * since we're counting 32, but then we're counting it again
                 * in the while, when we hit 32 (after deleting 2 and 4).
                 */
                // Another more non-obvious case would be if we didn't do
                /* if (cur_exp == k)
                 * {
                 *     ++nr_seqs;
                 * }
                 * in the 'while', *BUT* still kept the '|| aux == k' condition.
                 * A bit harder to find (imo), a test case for which such approach
                 * doesn't work is the following:
                 * 3 5
                 * 8 2 16
                 * normally, and this is what I was thinking about, leaving '|| aux == k'
                 * and removing the 'if' block in the 'while' means replacing '|| aux == l'
                 * with that 'if'; but, as per the test case, this won't work, since we can
                 * get a situation wherein the current number isn't equal to 2^k, but, adding
                 * that current number to 'cur_exp' makes 'cur_exp' >= 'k', and so having to remove
                 * elements from the queue, where, after removing some number of the first elements
                 * of the queue, the remaining elements of the queue *do* make up (to be) 'k', with
                 * no element being (equal to) 'k' itself.
                 */
                if (cur_exp == k)
                {
                    ++nr_seqs;
                }
                // not hard to see that if we get here, we do have to
                // delete from the queue elements until cur_exp is <= k,
                // since if cur_exp is >= k, we can't add any more
                // powers of 2, since they'll never be equal to k (and it is
                // stated that 1 cannot be given as an element).
                while (cur_exp >= k)
                {
                    cur_exp -= pows.front();
                    // 'if (aux == k)' doesn't work for input like
                    /* 2 2
                     * 4 4
                     * i.e., we might get cases where we count a sequence
                     * multiple times, and in this case, we already counted
                     * the first '4' in the 'if' above
                     */
                    // We might also get a more "blatant" input like 
                    /* 3 5
                     * 2 4 32
                     * wherein we will put and keep the first two elements in
                     * the queue; afterwards, we get to the third element, and since
                     * cur_exp is >= k, we delete elements from the queue until cur_exp is < k;
                     * but for every element in the queue, since aux = k, we add 1 to nr_seqs,
                     * totaling 3 sequences instead of 1, which is obviously wrong, as we should've
                     * just counted it once.
                     */ 
                    if (cur_exp == k)
                    {
                        ++nr_seqs;
                    }
                    pows.pop();
                }
            }
        }
        else
        {
            // empty queue, since we only need
            // contiguous sub-sequences.
            while (!pows.empty())
            {
                // We also need to do this...
                cur_exp -= pows.front();
                pows.pop();
            }
        }
    }

    ofstream fout("memory006.out");
    fout << nr_seqs;
}


// ID: #1839.
