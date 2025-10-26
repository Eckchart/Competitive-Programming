#include <fstream>
#include <algorithm>
typedef unsigned short US;
typedef unsigned long UL;
/* v = 1, 2;
 * 3 <= n < k <= 46.
 */
US v, n, k;
UL lengths[46];


int main()
{
    std::ifstream fisierIN("triunghi2.in");
    fisierIN >> v >> n >> k;
    for (US i = 0; i < n; ++i)
    {
        fisierIN >> lengths[i];
    }

    if (v == 1)
    {
        std::ofstream fisierOUT("triunghi2.out");
        UL min_elem = *std::min_element(lengths, lengths + n);
        // last_elem_1 -> last element per se;
        // last_elem_2 -> second-to-last element.
        UL new_elem, last_elem_1 = min_elem, last_elem_2 = min_elem;
        fisierOUT << min_elem << " " << min_elem << " ";

        for (US i = 2; i < k; ++i)
        {
            new_elem = last_elem_1 + last_elem_2;
            fisierOUT << new_elem << " ";
            last_elem_2 = last_elem_1;
            last_elem_1 = new_elem;
        }
    }
    else  // v = 2
    {
        std::ofstream fisierOUT("triunghi2.out");
        std::sort(lengths, lengths + n);
        // last_elem_1 -> last element per se;
        // last_elem_2 -> second-to-last element.
        UL new_elem, last_elem_1, last_elem_2;
        // the 'offset' variable is used to aid determine how many
        // more elements we have to output before reaching k outputted elements.
        US input_elems_pos, offset = 0;
        if (lengths[0] == lengths[1])
        {
            // getting here means we've outputted 2 elements from the
            // intial sequence, so no offset "needed" (we already
            // initialised it with 0, too).
            // + 0
            last_elem_1 = last_elem_2 = lengths[0];
            input_elems_pos = 2;    
        }
        else
        {
            last_elem_1 = last_elem_2 = 1;
            if (lengths[0] == 1)
            {
                input_elems_pos = 1;
                // we have outputted only 1 element from the initial sequence
                // (i.e. 1), so the offset is 1, since we also output an additional
                // 1, i.e. last_elem_2 (or last_elem_1, however you want to take it).
                // +1
                offset = 1;
            }
            else
            {
                input_elems_pos = 0;
                // + 2
                // we haven't outputted any element from the initial sequence (since,
                // what we're outputting is 1 1, and there are no 1's in the initial
                // sequence, therefore the offset is 2).
                offset = 2;
            }
        }
        fisierOUT << last_elem_2 << " " << last_elem_1 << " ";
      
        US i = input_elems_pos;
        for (; i < n; ++i)
        {
            fisierOUT << lengths[i] << " ";
        }

        for (; i < k - offset;)
        {
            new_elem = last_elem_1 + last_elem_2;
            // here, we're checking if we've got, basically, to a point where
            // we should output an element from the initial given sequence of
            // elements, *but* even if we pass the condition, we do not output
            // that element, since we already outputted all of them beforehand.
            if (input_elems_pos < n && new_elem + last_elem_1 > lengths[input_elems_pos])
            {
                new_elem = lengths[input_elems_pos++];
                last_elem_2 = last_elem_1;
                last_elem_1 = new_elem;
            }
            else
            {
                fisierOUT << new_elem << " ";
                last_elem_2 = last_elem_1;
                last_elem_1 = new_elem;
                ++i;
            }
        }
    }
}


// ID: #1029.
