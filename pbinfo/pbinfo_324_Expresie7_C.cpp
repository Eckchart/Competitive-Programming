#include <fstream>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>
#include <ios>
typedef int I;
I cur_nr = 0, final_sum = 0;
I len_seq;
std::string seq, cur_stringed_nr;


I get_square_val(std::vector<I> vec)
{
    I len_vec = vec.size();
    std::nth_element(vec.begin(), vec.begin() + (len_vec - 1) / 2, vec.end());
    return vec[(len_vec - 1) / 2];
}


// KADANE'S ALGORITHM (It works for all-negative arrays, too).
// See: 'https://cp-algorithms.com/others/maximum_average_segment.html';
// 'https://en.wikipedia.org/wiki/Maximum_subarray_problem#Kadane.27s_algorithm'.
// O(n) (time and space), n -> number of elements of array.
I get_round_val(std::vector<I> vec)
{
    I cur_sum = 0, final_sum = vec[0];
    for (I i = 0; i < vec.size(); ++i)
    {
        cur_sum += vec[i];
        final_sum = std::max(final_sum, cur_sum);
        cur_sum = std::max(cur_sum, 0);
    }
    return final_sum;
}


I round_paren_calc(I &i);
I square_paren_calc(I &i);


I main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("expresie7.in");
    fisierIN.tie(NULL);

    fisierIN >> seq;
    len_seq = seq.size();

    for (I i = 0; i < len_seq; ++i)
    {
        switch (seq[i])
        {
        case '(':
            final_sum += round_paren_calc(i);
            ++i;  // to avoid ',', which we "take into account" elsewhere.
            break;
        case '[':
            final_sum += square_paren_calc(i);
            ++i;  // to avoid ',', which we "take into account" elsewhere.
            break;
        
        default:
            // initialised by default with "", even when
            // not (initialised) in the global scope.
            std::string temp_nr;
            for (; seq[i] != ',' && i < len_seq; ++i)
            {
                temp_nr += seq[i];
            }
            final_sum += std::stoi(temp_nr);
        }
    }

    std::ofstream fisierOUT("expresie7.out");
    fisierOUT.tie(NULL);

    fisierOUT << std::count(seq.begin(), seq.end(), ',') + 1 << "\n";
    fisierOUT << final_sum;
}


I round_paren_calc(I &i)
{
    // I reckon this is initialised with no elements by default (yeah...).
    std::vector<I> round_vec;

    for (++i; i < len_seq; ++i)
    {
        switch (seq[i])
        {
            case ',':
                if (isdigit(seq[i - 1]))
                {
                    cur_nr = std::stoi(cur_stringed_nr);
                    round_vec.push_back(cur_nr);
                    cur_stringed_nr = "";
                }
                break;
            case '(':
                round_vec.push_back(round_paren_calc(i));
                break;
            case ')':
                if (cur_stringed_nr != "")
                {
                    cur_nr = std::stoi(cur_stringed_nr);
                    round_vec.push_back(cur_nr);
                    cur_stringed_nr = "";
                }
            
                return get_round_val(round_vec);
            case '[':
                round_vec.push_back(square_paren_calc(i));
                break;

            default:  // i.e. isdigit(seq[i]) or seq[i] = ,
                cur_stringed_nr += seq[i];
        }
    }
}


I square_paren_calc(I &i)
{
    std::vector<I> square_vec;

    for (++i; i < len_seq; ++i)
    {
        switch (seq[i])
        {
        case ',':
            if (isdigit(seq[i - 1]))
            {
                cur_nr = std::stoi(cur_stringed_nr);
                square_vec.push_back(cur_nr);
                cur_stringed_nr = "";
            }
            break;
        case '(':
            square_vec.push_back(round_paren_calc(i));
            break;
        case '[':
            square_vec.push_back(square_paren_calc(i));
            break;
        case ']':
            if (cur_stringed_nr != "")
            {
                cur_nr = std::stoi(cur_stringed_nr);
                square_vec.push_back(cur_nr);
                cur_stringed_nr = "";
            }

            return get_square_val(square_vec);

        default:  // i.e. isdigit(seq[i]) or seq[i] = ,
            cur_stringed_nr += seq[i];
        }
    }
}


// ID: #1067.