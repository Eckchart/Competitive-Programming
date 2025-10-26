#include <fstream>
#include <algorithm>  // std::find (pbinfo etc.)
#include <string>  // std::getline + others
#include <vector>
/* 1 <= M <= 50.000;
 * 1 <= X <= 1.000.
 */
// 'long' because there's no 'std::stou', for some reason.
long M, X;
std::string cur_str;
std::vector<long> queue;


// Returns the position of an element of the current 'queue';
// index begins at 1.
long pos(long q)
{
    long i = 1;
    for (long elem : queue)
    {
        // stops at the FIRST 'elem' found.
        if (elem == q)
        {
            return i;
        }
        ++i;
    }
}


int main()
{
    std::ifstream fisierIN("coada1.in");
    std::ofstream fisierOUT("coada1.out");
    fisierIN >> M;
    // See at the bottom.
    // std::cin >> std::ws doesn't really work, since it
    // asks the user for ADDITIONAL input / input that has
    // to be entered with the keyboard, and here
    // we're working with files..
    std::getline(fisierIN, cur_str);

    // yeet
    while (std::getline(fisierIN, cur_str))
    {
        // Commands are either of type 'push X' or 'query X'.
        if (cur_str[0] == 'p')  // push X
        {
            X = std::stol(cur_str.substr(5, cur_str.size() - 4));

            // X in queue
            if (std::find(queue.begin(), queue.end(), X) != queue.end())
            {
                queue.erase(queue.begin(), queue.begin() + pos(X));
            }
            // You still add 'X', even if it WAS in the queue.
            queue.push_back(X);
        }
        else  // query X
        {
            X = std::stol(cur_str.substr(6, cur_str.size() - 5));

            // X not in queue
            if (std::find(queue.begin(), queue.end(), X) == queue.end())
            {
                fisierOUT << "-1\n";
            }
            // X in queue
            else
            {
                fisierOUT << pos(X) << "\n";
            }
        }
    }
    fisierIN.close();
    fisierOUT.close();
    return 0;
}

/* 
 * Remember this!

 * When consuming whitespace-delimited input (e.g. int n; std::cin >> n;)
 * any whitespace that follows, including a newline character, will be left
 * on the input stream. Then when switching to line-oriented input, the first
 * line retrieved with getline will be just that whitespace.
 * In the likely case that this is unwanted behaviour, possible solutions include:

 * An explicit extraneous initial call to getline;
 * Removing consecutive whitespace with 'std::cin >> std::ws';
 * Ignoring all leftover characters on the line of input with
 * cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

 * Taken from 'https://en.cppreference.com/w/cpp/string/basic_string/getline'.
 */

// Note: "Both string::size and string::length are synonyms
// and return the exact same value."

// Note2: "myvec.erase(myvec.begin(), myvec.begin() + q)" to remove the first
// 'q' elements from the vector (index beginning at 1, inclusive for both).


// ID: #1598.