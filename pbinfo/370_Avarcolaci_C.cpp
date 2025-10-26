#include <fstream>
#include <vector>
using namespace std;
vector<int> output;


int main()
{
    short T;
    int N;

    ifstream fin("avarcolaci.in");
    fin >> T;

    for (short q = 0; q < T; ++q)
    {
        fin >> N;

        int cnt = 0, maj_elem = 0;

        for (int i = 0, werewolf_index; i < 2 * N; ++i)
        {
            fin >> werewolf_index;
            if (maj_elem == 0)
            {
                maj_elem = werewolf_index;
                cnt = 1;
            }
            else
            {
                if (maj_elem == werewolf_index)
                {
                    ++cnt;
                }
                else
                {
                    --cnt;
                    if (cnt == 0)
                    {
                        maj_elem = werewolf_index;
                        cnt = 1;
                    }
                }
            }
        }

        if (cnt != 0)
        {
            output.emplace_back(maj_elem);
        }
        else
        {
            output.emplace_back(0);
        }
    }

    fin.close();
    fin.open("avarcolaci.in");

    fin >> T;

    ofstream fout("avarcolaci.out");
    for (short q = 0; q < T; ++q)
    {
        fin >> N;
        int cnt = 0;
        for (int i = 0, werewolf_index; i < 2 * N; ++i)
        {
            fin >> werewolf_index;
            if (werewolf_index == output[q])
            {
                ++cnt;
            }
        }

        if (cnt > N)
        {
            fout << output[q] << "\n";
        }
        else
        {
            fout << "Mozart\n";
        }
    }
}


// Note: I guess you could also parse the current array into a string
// (an std::string would probably fit into the alloted memory, though
// just to be sure you should probably use a char[] (not 100% that even that
// would fit, though)) in the case that you need to pass it a second time,
// but I guess that's kind of overkill since you can just do this file
// trick instead.


// ID: #1115.
