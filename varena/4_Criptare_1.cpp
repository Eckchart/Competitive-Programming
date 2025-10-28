#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
typedef unsigned short US;
US n;
US len_K = 0, nr_encryptions = 0;
std::string K;
std::vector<std::string> encryptions;
std::unordered_map<std::string, US> nr_occs;


bool is_encryption(std::string &word)
{
    US diff1 = 'z' - K[0], diff2 = word[0] - 'a';
    US s = (diff1 + diff2) % 26;
    for (US i = 1; i < len_K; ++i)
    {
        diff1 = 'z' - K[i], diff2 = word[i] - 'a';
        if ((diff1 + diff2) % 26 != s)
        {
            return false;
        }
    }
    return true;
}


int main()
{
    std::ifstream fisierIN("criptare.in");
    fisierIN >> n >> K;
    len_K = K.size();

    std::string cur_word;
    for (US i = 0; i < n; ++i)
    {
        fisierIN >> cur_word;
        if (cur_word == K)
        {
            continue;
        }
        auto word_pos = std::find(encryptions.begin(), encryptions.end(), cur_word);
        if (word_pos != encryptions.end())
        {
            ++nr_occs[cur_word];
        }
        else if (is_encryption(cur_word))
        {
            ++nr_occs[cur_word];
            encryptions.push_back(cur_word);
        }
    }

    std::sort(encryptions.begin(), encryptions.end());
    std::ofstream fisierOUT("criptare.out");
    if (encryptions.size() == 0)
    {
        fisierOUT << "Nu exista";
    }
    else
    {
        for (const std::string &encryption : encryptions)
        {
            fisierOUT << encryption << " " << nr_occs[encryption] << "\n";
        }
    }
}

// done
