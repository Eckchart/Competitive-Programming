#include <fstream>
#include <string>
#include <ios>
using US = unsigned short;
using I = int;
using UL = unsigned long;
std::string s, T;
UL nr_transf, len_seq;


std::string get_round_paren(US& i);
std::string get_square_paren(US& i);


std::string round_paren_calc(US cur_nr, std::string &str)
{
    std::string res_str = "";
    for (US i = 0; i < cur_nr; ++i)
    {
        res_str += str;
    }
    return res_str;
}


std::string square_paren_calc(const std::string &str, const bool is_even)
{
    std::string counter_str = "";
    for (I i = str.size() - 1 - !is_even; i >= 0; --i)
    {
        counter_str += str[i];
    }
    return str + counter_str;
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("arh.in");
    fisierIN.tie(NULL);

    fisierIN >> s;
    len_seq = s.size();

    for (US i = 0; i < len_seq; ++i)
    {
        if (isdigit(s[i]))
        {
            ++nr_transf;
            T += get_round_paren(i);
        }
        else if (s[i] == '[')
        {
            ++nr_transf;
            T += get_square_paren(i);
        }
        else
        {
            T += s[i];
        }
    }

    std::ofstream fisierOUT("arh.out");
    fisierOUT.tie(NULL);
    fisierOUT << nr_transf << "\n" << T;
}


std::string get_round_paren(US& i)
{
    std::string cur_nr = "", round_str = "";
    bool ok = false;
    for (; i < len_seq; ++i)
    {
        if (isdigit(s[i]))
        {
            if (ok)
            {
                ++nr_transf;
                round_str += get_round_paren(i);
            }
            else
            {
                cur_nr += s[i];
            }
        }
        else if (s[i] == ')')
        {
            return round_paren_calc(std::stoul(cur_nr), round_str);
        }
        else if (s[i] == '[')
        {
            ++nr_transf;
            round_str += get_square_paren(i);
        }
        else if (s[i] == '(')
        {
            ok = true;
        }
        else
        {
            round_str += s[i];
        }
    }
}


std::string get_square_paren(US& i)
{
    std::string square_str = "";
    bool is_even;
    for (++i; i < len_seq; ++i)
    {
        if (s[i] == '*')
        {
            if (s[i - 1] == '[')
            {
                is_even = true;
            }
            else
            {
                is_even = false;
            }
        }
        else if (isdigit(s[i]))
        {
            ++nr_transf;
            square_str += get_round_paren(i);
        }
        else if (s[i] == '[')
        {
            ++nr_transf;
            square_str += get_square_paren(i);
        }
        else if (s[i] == ']')
        {
            return square_paren_calc(square_str, is_even);
        }
        else
        {
            square_str += s[i];
        }
    }
}


// ID: #3444.
