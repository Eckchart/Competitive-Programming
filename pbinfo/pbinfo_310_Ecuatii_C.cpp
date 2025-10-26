#include <fstream>
#include <cstring>
#include <iomanip>
#include <string>
typedef short S;
typedef unsigned short US;
typedef int I;
typedef double D;
US n;  // 1 <= n <= 10
std::string str_nr;
I nr1, nr1x, nr2, nr2x;
char eq[255];
char *left_member, *right_member;


void get_variables_lm(char* &left_member)
{
    US len_lm = strlen(left_member);
    for (US i = 0; i < len_lm; ++i)
    {
        if (isdigit(left_member[i]))
        {
            str_nr += left_member[i];
        }
        else if (left_member[i] == 'x')  // i.e. we've got to an x
        {
            // i.e. if it's 1 * x (which is written only as x)
            if (i == 0 || (i > 0 && !isdigit(left_member[i - 1])))
            {
                str_nr += "1";
            }
            nr1x += std::stoi(str_nr);
            str_nr = "";
        }
        else if (left_member[i] == '-')
        {
            if (str_nr != "")
            {
                nr1 += std::stoi(str_nr);
                str_nr = "";
            }
            str_nr += "-";
        }
        else if (str_nr != "")  // left_member[i] = '+'
        {
            nr1 += std::stoi(str_nr);
            str_nr = "";
        }
    }
    if (str_nr != "")
    {
        nr1 += std::stoi(str_nr);
        str_nr = "";
    }
}


void get_variables_rm(char* &right_member)
{
    US len_rm = strlen(right_member);
    for (US i = 0; i < len_rm; ++i)
    {
        if (isdigit(right_member[i]))
        {
            str_nr += right_member[i];
        }
        else if (right_member[i] == 'x')  // i.e. we've got to an x
        {
            // i.e. if it's 1 * x (which is written only as x)
            if (i == 0 || (i > 0 && !isdigit(right_member[i - 1])))
            {
                str_nr += "1";
            }
            nr2x += std::stoi(str_nr);
            str_nr = "";
        }
        else if (right_member[i] == '-')
        {
            if (str_nr != "")
            {
                nr2 += std::stoi(str_nr);
                str_nr = "";
            }
            str_nr += "-";
        }
        else if (str_nr != "")  // right_member[i] = '+'
        {
            nr2 += std::stoi(str_nr);
            str_nr = "";
        }
    }
    if (str_nr != "")
    {
        nr2 += std::stoi(str_nr);
        str_nr = "";
    }
}


inline void reset()
{
    nr1 = nr2 = nr1x = nr2x = 0;
}


int main()
{
    std::ifstream fisierIN("ecuatii.in");
    std::ofstream fisierOUT("ecuatii.out");
    fisierIN >> n;
    for (US i = 0; i < n; ++i)
    {
        fisierIN >> eq;   
        left_member = strtok(eq, "=");
        right_member = strtok(NULL, "=");
        get_variables_lm(left_member);
        get_variables_rm(right_member);
        if (nr1x == nr2x)
        {
            if (nr1 == nr2)
            {
                fisierOUT << "infinit\n";
            }
            else
            {
                fisierOUT << "imposibil\n";
            }
        }
        else
        {
            D x = (D)(nr2 - nr1) / (nr1x - nr2x);
            fisierOUT << std::setprecision(4) << std::fixed << x << "\n";
        }
        reset();
    }
}


// ID: #1536.