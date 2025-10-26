#include <fstream>
#include <algorithm>  // std::sort
// 'k' - output variable, used as a counter.
unsigned n, T, t, V[1000], k = 0, s = 0, contestant;  // 1 < n, T <= 1.000

int main()
{
    std::ifstream fisierIN("masini.in");
    fisierIN >> n >> T;
    // Putting the times required for the
    // reparation of cars into a vector. 
    for (unsigned i = 0; i < n; ++i)
    {
        fisierIN >> t;
        V[i] = t;
    }
    fisierIN.close();

    // Sorting the vector, intially containing the elements
    // as they are given in the file, in an ascending order.
    std::sort(V, V + n);
    
    // 'for' block stops only when 's' STRICTLY surpasses the value of T.
    for (unsigned i = 0; s <= T; ++i)
    {
        s += V[i];
        ++k;
    }
    std::ofstream fisierOUT("masini.out");
    /* Since we put 's <= T', EVEN if we (sometimes) get 's' to be equal to
     * 'T', the block ALWAYS executes one more additional time (if we put
     * 's < T', the block wouldn't execute an additional time if the resulting
     * 's' were equal to T, but WOULD otherwise execute if it would be
     * strictly smaller than it, this issue being completely resolved in the
     * case where we put 's <= T' since writing 'k - 1' ALWAYS gives the
     * correct output, whereas when writing 's < T', we would need to check
     * if 's' were equal to 'T' and then only write 'k' accordingly).
     */
    fisierOUT << k - 1;
    fisierOUT.close();
    return 0;
}


// ID: #91.