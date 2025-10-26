#include <fstream>
#include <algorithm>
#include <string>
#include <unordered_map>
using namespace std;
using US = unsigned short;
US nr_rows, len_en_mess, len_kw;
unordered_map<char, US> kw_pos;
string encrypted_message, keyword, res_str;
char decrypted_message_matrix[200][20];
US matrix_col[200];


void precalc()
{
    // Character positions in the 'keyword' string.
    for (US i = 0; i < len_kw; ++i)
    {
        kw_pos[keyword[i]] = i;
    }
    
    // Get column positions.
    sort(begin(keyword), end(keyword));
    for (US i = 0; i < len_kw; ++i)
    {
        matrix_col[i] = kw_pos[keyword[i]];
    }
}


void write_to_matrix(string str, US col)
{
    for (US i = 0; i < nr_rows; ++i)
    {
        decrypted_message_matrix[i][col] = str[i];
    }
}


void output()
{
    // It's stated in the problem's description that the number of
    // columns is the length of the keyword.
    const US &nr_cols = len_kw;

    for (US i = 0; i < nr_rows; ++i)
    {
        for (US j = 0; j < nr_cols; ++j)
        {
            switch (decrypted_message_matrix[i][j])
            {
            case '*':
                res_str += " ";
                break;

            default:
                res_str += decrypted_message_matrix[i][j];
            }
        }
    }

    ofstream fout("criptare1.out");
    fout << res_str;
}
 

int main()
{
    ifstream fin("criptare1.in");

    fin >> encrypted_message >> keyword;
    len_en_mess = encrypted_message.size();
    len_kw = keyword.size();
    precalc();

    nr_rows = len_en_mess / len_kw;
    if (len_en_mess % len_kw != 0)
    {
        ++nr_rows;
    }

    US beg_str_col = 0;
    for (US cur_str_col = 0; beg_str_col < len_en_mess; beg_str_col += nr_rows, ++cur_str_col)
    {
        // For 'matrix_col[]', we could have also done 'matrix_col[beg_str_col / nr_rows]', instead
        // of making an explicit indexing variable, but I made it anyway just to be a bit more clear.
        write_to_matrix(encrypted_message.substr(beg_str_col, nr_rows), matrix_col[cur_str_col]);
    }

    output();
}


// ID: #2417.