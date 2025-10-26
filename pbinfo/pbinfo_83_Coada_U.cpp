#include <iostream>
#include <cstring>  // strlen
#include <string>  // std::stoll
#include <vector>
long long n, cur_element, output_element, nr_elements = 0;
std::vector<long long> input, output;
char input_text[14];
std::string push_parameter;

int main()
{
    std::cin >> n; std::cout << "";
    std::cin.getline(input_text, 14);
    for (unsigned long long i = 0; i < n; ++i)
    {
        std::cin.getline(input_text, 14);
        // i.e. 'push X', where the number of `X`'s 
        // digits are in the interval [1, 7].
        if (strlen(input_text) >= 6 && input_text[5] != ' ')
        {
            for (unsigned i = 5; i < strlen(input_text); ++i)
                { push_parameter += input_text[i]; }
            // std::stoll -> converts to 'long long' type.
            cur_element = std::stoll(push_parameter);
            input.push_back(cur_element);
            ++nr_elements;
            push_parameter = "";  // Resetting.
        }

        // i.e. 'front'
        else if ((strlen(input_text) == 5) || (strlen(input_text) == 6 && input_text[5] == ' '))
        {
            if (nr_elements != 0)
                { output.push_back(input[0]); }
        }

        // i.e. 'pop'
        else
        {
            // i.e. if the queue is empty, go to next iteration.
            if (nr_elements == 0)
                { continue; }

            else if (nr_elements == 1)
                // Removing the only element, which therefore is also the "last" one.
                { input.pop_back(); }

            // nr_elements -> AT LEAST 2.
            else
            {
                for (unsigned long long q = 0; q < input.size() - 1; ++q)
                    { input[q] = input[q + 1]; }
                /* Removing the last element, which, at this point,
                 * just a copy of the second last element which means
                 * we don't need it anymore.
                 */
                input.pop_back();  // *OR* input.erase(input.begin() + (input.size() - 1));
                // nr_elements is > 0 if we get here, since if it's zero,
                // we just 'continue' as done above.
                --nr_elements;
            }
        }
    }
    for (unsigned long long i = 0; i < output.size(); ++i)
        { std::cout << output[i] << "\n"; }
    return 0;
}


// ID: #876.