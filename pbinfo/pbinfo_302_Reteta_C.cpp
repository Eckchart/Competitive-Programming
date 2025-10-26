#include <fstream>
#include <string>
#include <map>
#include <utility>
typedef unsigned short US;
typedef unsigned long UL;
std::string recipe;  // 1 <= recipe.size() <= 1.000
std::string cur_word = "", cur_nr = "";
UL tot_prep_time = 0;
// quants -> quantities
// values (i.e. the 'unsigned long's) are, thankfully, initialised with 0;
// also, the keys (the 'std::string's) are automatically ordered (lexicographically
// (i.e., alphabetically)), since we're using an std::map (instead of an std::unordered_map).
std::map<std::string, UL> quants;


int main()
{
    std::ifstream fisierIN("reteta.in");
    std::getline(fisierIN, recipe);
    bool prepping_time = false;
    for (US i = 0; i < recipe.size(); ++i)
    {
        if (isalpha(recipe[i]))
        {
            cur_word += recipe[i];
        }
        else if (isdigit(recipe[i]))
        {
            cur_nr += recipe[i];
        }
        else if (recipe[i] == ' ' && cur_nr != "")
        {
            if (prepping_time)
            {
                tot_prep_time += std::stoul(cur_nr);
                // Resetting.
                prepping_time = false;
                cur_nr = "";
            }
            else
            {
                quants[cur_word] += std::stoul(cur_nr);
                // Resetting.
                cur_word = cur_nr = "";
            }
        }
        else if (recipe[i] == ')')
        {
            if (prepping_time) 
            {
                tot_prep_time += std::stoul(cur_nr);
                // Resetting.
                prepping_time = false; 
                cur_nr = "";
            }
            prepping_time = true;
            // no need to check that cur_nr != "", too.
            if (cur_word != "")
            {
                quants[cur_word] += std::stoul(cur_nr);
                // Resetting.
                cur_word = cur_nr = "";
            }
        }
    }

    std::ofstream fisierOUT("reteta.out");
    // not hard to see that, for the last preparation time, we won't
    // actually get to add it to the total preparation time, since
    // the recipe will end before that, but we can do it like this instead.
    fisierOUT << tot_prep_time + std::stoul(cur_nr) << "\n";
    // using & so we don't have to make a copy (every time)...;
    // the const is mandatory (you can also place it before std::pair<>)
    for (std::pair<const std::string, UL> &atts : quants)
    {
        // atts is in fact a pointer, but it gets dereferenced
        // automatically (so that we don't have to do atts->first).
        fisierOUT << atts.first << " " << atts.second << "\n";
    }
}


// ID: #1098.