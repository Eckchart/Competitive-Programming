#include <fstream>
#include <ios>
#include <unordered_map>
#include <vector>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
const UL M = 20011;
UL n, k;
US nr;
UL nr_partitions, nr_subseqs;
// A (certain) position of the vector will only
// have the respective partition's highest element,
// since that is actually the only thing we need,
// the highest element of the current partition.
vector<US> partitions;
bool have_inserted_val;
unordered_map<US, UL> occ;


int main()
{
    ios::sync_with_stdio(0);
    ifstream fin("calcule.in");
    fin.tie(0);

    fin >> n >> k;
    partitions.reserve(n);
    occ.reserve(k);
    // We need to account for the element with the zero-th index of the prefix sums
    // (in this case we're not using a vector for the prefix sums since we just need
    // their last (current) value), which is actually 0; note that we only need the
    // element with zero-th index, i.e. only one element which is 0, simply for the
    // sequences divisible by k which begin at the first element of the sequence;
    // I reckon that sequences divisibile by k which begin at their first element
    // must always have their corresponding value at the *j* index of the *PREFIX_SUM* vector
    // be 0 (i.e. if [1, j] are the indices delimiting the sequence, then prefix_sum[j] = 0),
    // otherwise I reckon we'd initialise another such value in the range [0, k) with 1.
    // In fact, I think this might be it:
    // As per this https://www.geeksforgeeks.org/count-sub-arrays-sum-divisible-k/, and
    // also by some logic:
    // sum(1, j) = sum(1, j) - sum(0, 0); I think it makes quite a lot of sense to consider
    // sum(0, 0) = 0, since we're basically not adding anything and 0 is the neutral element
    // for the addition operation and all, too. Now, it is quite known that we can write
    // any number as q * k + r, where q is the quotient (floor(sum(0, 0) / k)) and r is the remainder
    // (sum(0, 0) % k); since we consider sum(0, 0) to be 0, it results that floor(sum(0, 0) / k) = 0,
    // and that sum(0, 0) % k = 0 = r, as well. As the post says, in order to have sum(1, j) divisible
    // by k, the remainder of sum(1, j) % k must be equal to sum(0, 0) % k (or r1 = r2 (mod k)); since
    // we've established that sum(0, 0) % k = 0, then sum(1, j) % k also must equal to 0 if we were to
    // have sum(1, j) divisible by k, which means that by the time we got to a position whose value equals
    // 0 in the prefix sums, we must have already counted 0 as "encountered" once, in order for the handshake
    // formula to give us 1, instead of 0, (for two positions, one at the zero-th index and one at some
    // index j, for more positions it's obvious what happens), i.e. in order to count the sequence [1, j],
    // as per the handshake formula's method of doing the pairings for n numbers.
    // Note: removing this and doing 'nr_subseqs = (nr_subseqs + occ[0]) % M' (i.e. adding to the result
    // the number of elements in the prefix sums (vector) equal to 0, without counting the zero-th element (= 0))
    // also works, and the reason is that, if we haven't initialised occ[0] with 1, then that means
    // that we won't be counting subsequences beginning at 1 (the first element of the sequence). Thus,
    // we simply need to add to the result (the number of) all the subsequences beginning at 1 and ending
    // at j, where prefix_sum[j] = 0 (because of what I've said above), and there are exactly n - 1 such
    // subsequences if n is the total number of zeroes in the prefix sums (vector), including the zero-th element
    // of the prefix sums (vector), or just n subsequences, excluding the zero-th element of the prefix sums (vector);
    // an intuitive way to look at it is this: W.L.O.G., say those subsequences' 'j' indices are 1 2 3 4 5 (not
    // hard to see that it doesn't matter if the indices aren't consecutive); coupling them with the zero-th
    // index simply means doing 0 1, 0 2, 0 3, 0 4, 0 5 etc., but, as an addition, since the subsequences
    // begin at i + 1 (and our i is 0, in this case), the subsequences' actual delimiting indices would be
    // 1 1 (only one element in this case, i.e. the first element in the given sequence is a multiple of k,
    // don't let the duplicate confuse you), 1 2, 1 3, 1 4, 1 5, so, all in all, it's really just like enumerating
    // the elements equal to 0 in the prefix sums (vector).
    occ[0] = 1;
    for (UL i = 0, cur_pref_sum = 0; i < n; ++i, have_inserted_val = false)
    {
        fin >> nr;

    FIRST_TASK:
        // Very important that you traverse through the elements of the vector
        // themselves, and not make copies of them, i.e. that you pass each element by
        // reference and not by value (or some stuff/words of the sort...).
        for (US &part_nr : partitions)   
        {
            if (nr > part_nr)
            {
                part_nr = nr;
                have_inserted_val = true;
                break;
            }
        }
        if (!have_inserted_val)
        {
            ++nr_partitions;
            partitions.emplace_back(nr);
        }

    SEC_TASK:
        cur_pref_sum = (cur_pref_sum + nr) % k;
        // it's like doing '++occ[pref_sum[i + 1]]' (or '++occ[nr % k]'),
        // but we're doing it modulo M, so it's easier when we actually count the
        // subsequences.
        occ[cur_pref_sum] = (occ[cur_pref_sum] + 1) % M;
    }

_SEC_TASK:
    for (US i = 0; i < k; ++i)
    {
        nr_subseqs = (nr_subseqs + (occ[i] * (occ[i] - 1)) / 2) % M;
    }
    
    ofstream fout("calcule.out");
    // You could have also done 'partitions.size()', but this is pretty much
    // just faster (in practice that is, since I reckon they have the same
    // complexity nonetheless), even if it makes the program a *bit* more
    // convoluted.
    fout << nr_partitions << "\n" << nr_subseqs;
}


// ID: #1037.
