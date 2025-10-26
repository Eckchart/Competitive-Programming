#include <fstream>  // std::ifstream, std::ofstream
#include <algorithm>  // std::remove(), std::sort()
#include <utility>  // std::pair<>
#include <climits>  // USHRT_MAX
#include <set>  // std::set<>, myset.find()
// std::vector<>, myvec.resize(), myvec.erase(), myvec.begin(), myvec.end()
#include <vector>
using S = short;
using US = unsigned short;
US N;
US diff = USHRT_MAX;
std::vector<US> balls, extr_balls;
std::set<US> extr_balls2;
std::pair<US, US> min_nr = {USHRT_MAX, 0}, max_nr;


int main()
{
    std::ifstream fisierIN("loto.in");
    fisierIN >> N;
    // must do these if you want to assign the numbers to the vectors in
    // 'myvector[index] = number' form (because, otherwise, it would mean
    // we would assign an element at an index which doesn't exist, since
    // its size (the vector's) is basically 0).
    balls.resize(N);
    extr_balls.resize(6);
    
    for (US i = 0; i < N; ++i)
    {
        fisierIN >> balls[i];
    }
    for (US i = 0; i < 6; ++i)
    {
        fisierIN >> extr_balls[i];

        extr_balls2.insert(extr_balls[i]);
        if (extr_balls[i] < min_nr.first)
        {
            min_nr.first = extr_balls[i];
            min_nr.second = i;
        }
        if (extr_balls[i] > max_nr.first)
        {
            max_nr.first = extr_balls[i];
            max_nr.second = i;
        }
    }

    // GET MIN_VAL.
    for (US i = 0, cur_diff; i < N; ++i)
    {
        cur_diff = abs(balls[i] - min_nr.first);  

        if (extr_balls2.find(balls[i]) != extr_balls2.end())
        {
            continue;
        }

        if (cur_diff < diff)
        {
            diff = cur_diff;
            extr_balls[min_nr.second] = balls[i];
        }
        else if (cur_diff == diff &&
                balls[i] > extr_balls[min_nr.second])
        {
            extr_balls[min_nr.second] = balls[i];
        }
    }
    balls.erase(std::remove(balls.begin(), balls.end(), extr_balls[min_nr.second]), balls.end());  // remove min_element in vector
    diff = USHRT_MAX;  // reset

    // GET MAX_VAL
    // it's 'N - 1' (and not N) because we removed 'extr_balls[min_nr.second]'.
    for (US i = 0, cur_diff; i < N - 1; ++i)
    {
        cur_diff = abs(balls[i] - max_nr.first);  

        if (extr_balls2.find(balls[i]) != extr_balls2.end())
        {
            continue;
        }

        if (cur_diff < diff)
        {
            diff = cur_diff;
            extr_balls[max_nr.second] = balls[i];
        }
        else if (cur_diff == diff &&
                balls[i] > extr_balls[max_nr.second])
        {
            extr_balls[max_nr.second] = balls[i];
        }
    }

    std::sort(extr_balls.begin(), extr_balls.end());
    std::ofstream fisierOUT("loto.out");
    for (US i = 0; i < 6; ++i)
    {
        fisierOUT << extr_balls[i] << " ";
    }
}


// ID: #1085.