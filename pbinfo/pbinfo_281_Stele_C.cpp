#include <fstream>
#include <cstring>  // strlen(), memset()
#include <cmath>  // floor(), log10()
typedef unsigned short US;
typedef unsigned long UL;
typedef US big_nr[40];
/* c = 1, 2;
 * 1 <= g <= 1.000;
 * 1 <= s <= 2^26 - 1.
 */
US c, g;
UL decodings[123];
char encodings[26];
char s[421];
US vec_cur_nr[16];
big_nr a, final_sum, cur_product, cur_sum;


bool divide(big_nr x, US n = 2)
{
    US r = 0;
    for (US i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
    return r;
}


void multiply(big_nr x, UL y)
{
    // should be at least 'unsigned' for this problem.
    UL t = 0;
    for (US i = 1; i <= x[0]; ++i, t /= 10)
    {
        t += x[i] * y;
        x[i] = t % 10;
    }
    while (t != 0)
    {
        x[++x[0]] = t % 10;
        t /= 10;
    }
}


void add(big_nr x, UL y)
{
    US t = 0;
    if (x[0] < floor(log10(y)) + 1)
    {
        x[0] = floor(log10(y)) + 1;
    }
    for (US i = 1; i <= x[0]; ++i, t /= 10, y /= 10)
    {
        t = x[i] + y % 10 + t;
        x[i] = t % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


void Add(big_nr x, big_nr y)
{
    US t = 0;
    if (x[0] < y[0])
    {
        x[0] = y[0];
    }
    for (US i = 1; i <= x[0]; ++i, t /= 10)
    {
        t = x[i] + y[i] + t;
        x[i] = t % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


void convert(char q[])
{
    a[0] = strlen(q);
    for (US i = a[0]; i >= 1; --i)
    {
        a[i] = s[a[0] - i] - '0';
    }
}


void init_encodings_decodings()
{
    for (UL nr = 1, i = 0, chr = 'a'; i <= 25; ++i, ++chr, nr <<= 1)
    {
        decodings[chr] = nr;
        encodings[i] = chr;
    }
}


int main()
{
    init_encodings_decodings();
    std::ifstream fisierIN("stele.in");
    fisierIN >> c;
    if (c == 1)
    {
        fisierIN >> s;
        convert(s);
        std::ofstream fisierOUT("stele.out");
        // Condition basically says 'while a is not 0 do...'.
        for (US i = 0; a[1] != 0 || a[0] != 1; ++i)
        {
            if (divide(a) == 1)
            {
                fisierOUT << encodings[i];
            }
        }
    }
    else
    {
        fisierIN >> g;
        for (US i = 0; i < g; ++i)
        {
            fisierIN >> s;
            for (US j = 0, nr_index = 0; j < strlen(s); ++j)
            {
                if (isdigit(s[j]))
                {
                    vec_cur_nr[nr_index++] = s[j] - '0';
                }
                else if (vec_cur_nr[0] == 0)
                {
                    add(cur_sum, decodings[s[j]]);
                }
                else
                {
                    // Putting vec_cur_nr into cur_product.
                    cur_product[0] = nr_index;
                    for (US k = nr_index; k >= 1; --k)
                    {
                        cur_product[k] = vec_cur_nr[nr_index - k];
                    }
                    multiply(cur_product, decodings[s[j]]);
                    Add(cur_sum, cur_product);
                    
                    // Reset stuff.
                    memset(vec_cur_nr, 0, sizeof vec_cur_nr);

                    // cur_product actually needed to be reset, otherwise for input
                    // like
                    /* 2
                     * 1
                     * 365k1216l5415m16704n24504o11254p24698q1702r23209s5629t23830u32505v19574w16513x11529y13026z
                     * it would give 957089574400 instead of 956089574400, so yeah (more specifically, since
                     * cur_product was not reset, when cur_product's first 9 elements were 223084544, and cur_sum's
                     * were 2550735872, which is 10 elements, we would get to a point where, since cur_sum's elements
                     * were 1 more than cur_product's, we'd have to do cur_sum[10] + cur_product[10], where cur_product[10]
                     * should normally be 0 (even if it surpasses the number of digits of the number cur_product currently
                     * holds), but, since we never reset it, it was 1 (from previous operations etc.), thus the erroneous
                     * result(s))).
                     */
                    memset(cur_product, 0, sizeof cur_product);
                    nr_index = 0;
                }
            }
            Add(final_sum, cur_sum);

            memset(cur_sum, 0, sizeof cur_sum);  // Resetting.
        }
        
        // Output final sum.
        std::ofstream fisierOUT("stele.out");
        for (US i = final_sum[0]; i >= 1; --i)
        {
            fisierOUT << final_sum[i];
        }
    }
}

// OOoOo weee!


// ID: #1706.