#include <fstream>
#include <queue>
#include <utility>
const unsigned short nr_dirs = 4;
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
unsigned short N;
short A[252][252], guards_pos[251][251];
char cur_line[250];
std::queue<std::pair<unsigned short, unsigned short>> Q;


void border()
{
    for (unsigned short i = 0; i <= N + 1; ++i)
    {
        A[i][0] = A[0][i] = A[N + 1][i] = A[i][N + 1] = -1;
    }
}


void lee()
{
    while (!Q.empty())
    {
        std::pair<short, short> cur_pos = Q.front();
        Q.pop();

        for (unsigned short i = 0; i < nr_dirs; ++i)
        {
            short new_line = cur_pos.first + dx[i];
            short new_col = cur_pos.second + dy[i];

            if (A[new_line][new_col] == 0 && guards_pos[new_line][new_col] != 'P')
            {
                A[new_line][new_col] = A[cur_pos.first][cur_pos.second] + 1;
                Q.push({ new_line, new_col });
            }
        }
    }
}


void write_output_to_file()
{
    std::ofstream fisierOUT("muzeu.out");
    for (unsigned short i = 1; i <= N; ++i)
    {
        for (unsigned short j = 1; j <= N; ++j)
        {
            fisierOUT << (A[i][j] == 0 && guards_pos[i][j] != 'P' ? -1 : A[i][j]) << " ";
        }
        fisierOUT << "\n";
    }
    fisierOUT.close();
}


int main()
{
    std::ifstream fisierIN("muzeu.in");
    fisierIN >> N;
    border();
    for (unsigned short i = 1; i <= N; ++i)
    {
        fisierIN >> cur_line;
        for (unsigned short j = 0; j < N; ++j)
        {
            if (cur_line[j] == '#')
            {
                A[i][j + 1] = -2;
            }
            else if (cur_line[j] == 'P')
            {
                guards_pos[i][j + 1] = 'P';
                Q.push({ i, j + 1 });
            }
        }
    }
    fisierIN.close();

    lee();
    write_output_to_file();
    return 0;
}

// Note: interesting (alternative) way of doing 'Q.push(std::make_pair(x, y))'
// (i.e. doing 'Q.push({ x, y })' instead) (ONLY FOR C++11 AND ONWARDS).


// done