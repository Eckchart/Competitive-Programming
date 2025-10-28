#include <fstream>
#include <cstring>
unsigned Q, option, Si, Di;
char perm[30], pass[505], seq[505];
int res_perm[123];


void convert_to_ascii()
{
    for (unsigned i = 0, j = 'a'; i < 26; ++i, ++j)
    {
        res_perm[j] = (int) perm[i];
    }
}


int main()
{
    std::ifstream fisierIN("dvorak.in");
    std::ofstream fisierOUT("dvorak.out");

    fisierIN >> Q >> perm >> pass;

    convert_to_ascii();

    for (unsigned i = 0; i < Q; ++i)
    {
        fisierIN >> option;
        if (option == 1)
        {
            fisierIN >> Si >> Di;
            --Si, --Di;
            for (unsigned i = Si; i <= Di && i < strlen(pass); ++i)
            {
                int cur_chr = pass[i];
                pass[i] = res_perm[cur_chr];
            }
        }
        else  // option = 2 
        {
            fisierIN >> seq;
            if (strstr(pass, seq) != NULL)
            {
                fisierOUT << "Da\n";
            }
            else
            {
                fisierOUT << "Nu\n";
            }
        }
    }
    fisierIN.close();
    fisierOUT.close();

    return 0;
}


// done
