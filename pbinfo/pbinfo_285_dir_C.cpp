#include <fstream>
#include <vector>  // std::vector()
#include <algorithm>  // std::sort()
#include <string>  // std::string
typedef unsigned short US;
std::string s = "";  // 1 <= len(s) <= 1.600
char cur_letter;
std::vector<std::string> dirs, cur_path;
US N = 0;


void push_file()
{
    std::string stringed_cur_path = "";
    for (std::string word : cur_path)
    {
        stringed_cur_path += word;
    }
    dirs.push_back(stringed_cur_path + "\n");
}


int main()
{
    std::ifstream fisierIN("dir.in");
    while (fisierIN >> cur_letter)
    {
        if (isalnum(cur_letter))
        {
            s += cur_letter;
        }
        else
        {
            if (cur_letter == '(')
            {
                cur_path.push_back(s + "\\");
            }
            else if (cur_letter == ',')
            {
                // if we've encountered a file
                if (!s.empty() && islower(s.front()))
                {
                    ++N;
                    cur_path.push_back(s);
                    // push file here etc..
                    push_file();
                    // delete file
                    cur_path.pop_back();
                }
            }
            else  // cur_letter = ')'
            {
                // if we've encountered a file
                if (!s.empty())
                {
                    ++N;
                    cur_path.push_back(s);
                    push_file();
                    // delete file + folder 
                    cur_path.pop_back();
                    cur_path.pop_back();
                }
                // "closing" (i.e.) deleting last encountered folder.
                // we get here if we've encountered an empty folder, and
                // now are closing it.
                else if (!cur_path.empty())
                {
                    cur_path.pop_back();
                }
            }
            s = "";  // Resetting.
        }
    }


    std::sort(dirs.begin(), dirs.end());
    std::ofstream fisierOUT("dir.out");
    fisierOUT << N << "\n";
    for (std::string& str : dirs)
    {
        fisierOUT << str;
    }
}


// ID: #2168.