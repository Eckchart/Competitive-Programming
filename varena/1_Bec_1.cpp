#include <fstream>
#include <utility>
typedef unsigned short US;
/* P = 1, 2;
 * 1 <= N, M <= 150;
 * 1 <= K <= N, M;
 * 1 <= K <= 100;
 * 1 <= A <= N;
 * 1 <= B <= M;
 * 1 <= C <= 10.000.
 */
US P, N, M, K;
US A, B, C;
US cur_nr_lightbulbs = 0, max_nr_lightbulbs = 0;
short cur_line, cur_col;
bool Q[155][155];


struct Elements
{
    // @consum -> consumption
    US line, col, consum;
} atts[101];


inline US my_abs(short p)
{
    return p > 0 ? p : -p;
}


// (Euclid's algorithm)
US gcd(US a, US b)
{
    if ((a == 0 && b != 1) || (a != 1 && b == 0))
    {
        return 0;
    }
    
    US aux;
    while (b)
    {
        aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    std::ifstream fisierIN("bec.in");
    fisierIN >> P >> N >> M >> K;
    if (P == 1)    
    {
        for (US i = 1; i <= K; ++i)
        {
            // C is useless if P = 1.
            fisierIN >> A >> B >> C;
            atts[i] = {A, B, C};
            // mark lightbulb positions with 1.
            Q[A][B] = 1;
        }
        for (US i = 1; i <= K; ++i)
        {
            cur_line = atts[i].line;
            cur_col = atts[i].col;
            for (US k = 1; k <= N; ++k)
            {
                for (US j = 1; j <= M; ++j)
                {
                    if (gcd(abs(cur_line - k), abs(cur_col- j)) == 1 &&
                        Q[k][j] == 0)
                    {
                        ++cur_nr_lightbulbs;
                    }
                }
            }
            if (cur_nr_lightbulbs > max_nr_lightbulbs)
            {
                max_nr_lightbulbs = cur_nr_lightbulbs;
            }
            cur_nr_lightbulbs = 0;
        }
        std::ofstream fisierOUT("bec.out");
        fisierOUT << max_nr_lightbulbs;
    }
    else if (P == 2)
    {
        US final_line, final_col, final_consum = 0;
        for (US i = 1; i <= K; ++i)
        {
            fisierIN >> A >> B >> C;
            atts[i] = {A, B, C};
            // mark lightbulb positions with 1.
            Q[A][B] = 1;
        }
        for (US i = 1; i <= K; ++i)
        {
            cur_line = atts[i].line;
            cur_col = atts[i].col;
            for (US k = 1; k <= N; ++k)
            {
                for (US j = 1; j <= M; ++j)
                {
                    if (gcd(abs(cur_line - k), abs(cur_col - j)) == 1 &&
                        Q[k][j] == 0)
                    {
                        ++cur_nr_lightbulbs;
                    }
                }
            }
            if (cur_nr_lightbulbs > max_nr_lightbulbs)
            {
                max_nr_lightbulbs = cur_nr_lightbulbs;
                final_line = cur_line;
                final_col = cur_col;
                final_consum = atts[i].consum;
            }
            // making sure we're getting the lightbulb with the
            // lowest cost.
            else if (cur_nr_lightbulbs == max_nr_lightbulbs &&
                     atts[i].consum < final_consum)
            {
                final_line = cur_line;
                final_col = cur_col;
                final_consum = atts[i].consum;
            }
            cur_nr_lightbulbs = 0;
        }
        std::ofstream fisierOUT("bec.out");
        fisierOUT << final_line << " " << final_col;   
    }
}


// done
