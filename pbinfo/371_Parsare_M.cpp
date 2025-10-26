#include <fstream>
#include <algorithm>
using namespace std;
const int BUFFER_SIZE = 25E4;
char BUFFER[BUFFER_SIZE];
// It's important we initialise '_max' with -1e5 (or lower),
// since we may get input where there are only negative numbers
// and if we were to initialise '_max' with 0, then in the end we'd
// still get 0 in that case; lower bound for the given numbers is
// -100.000, so yeah.
int _max = -1e5, nr, sign = 1;
FILE* fin = fopen("parsare.in", "r");


void PARSE_BUFFER()
{
    fread(BUFFER, 1, BUFFER_SIZE, fin);

    // I also want to point out that doing 'BUFFER[cur_pos]' (for the condition),
    // instead of 'cur_pos < strlen(BUFFER)' *greatly* reduces the running time :)
    for (int cur_pos = 0; BUFFER[cur_pos]; ++cur_pos)
    {
        if (BUFFER[cur_pos] == '-')
        {
            sign = -1;
        }
        else if (BUFFER[cur_pos] == ' ')
        {
            _max = max(_max, sign * nr);

            // Reset.
            nr = 0;
            sign = 1;
        }
        else if (BUFFER[cur_pos] >= '0' && BUFFER[cur_pos] <= '9')
        {
            nr = nr * 10 + BUFFER[cur_pos] - '0';
        }

        // For when the total number of characters of the given string isn't
        // a multiple of BUFFER_SIZE; if we don't do this, then after reading
        // the remaining number of characters (which are less than BUFFER_SIZE)
        // (let's note the number x), then on positions x, x + 1, ..., BUFFER_SIZE
        // we'll have the characters from the previous reading of the input, which
        // isn't good :)
        // This is equivalent to 'BUFFER[cur_pos] = '\0'', btw.
        // Apparently it's faster (at least that's what it shows on pbinfo) if we
        // use memset (for 'the size of the current BUFFER' number of positions)
        // after this 'for'? Doesn't make much sense, so I'm leaving it like this
        // (it obviously doesn't/wouldn't make much of a difference in time nonetheless,
        // even if it is in fact faster with memset)..
        BUFFER[cur_pos] = 0;
    }
}


int main()
{
    while (!feof(fin))
    {
        PARSE_BUFFER();
    }

    ofstream fout("parsare.out");
    
    // (Doing it like this) because there isn't a space after the
    // last number of the sequence and so we won't be 'checking'
    // the last number in the 'PARSE_BUFFER' function's 'for'.
    fout << max(_max, sign * nr);
}


// ID: #2081.
