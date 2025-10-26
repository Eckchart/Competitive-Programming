#include <fstream>
#include <queue>
#include <utility>
typedef unsigned short US;
typedef long long LL;
const US nr_dirs = 4;
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
US n, m;  // 1 <= n, m <= 500
// 'P' has the meaning given in the problem's description.
// 'cur_nr_parcel' represents the current fertility of a zone of
// a parcel in the matrix (i.e. the current number of a
// certain area in the matrix), in which all the other
// zones have the same fertility (i.e. number).
LL P = 0, cur_nr_parcel = 0, last_max_val = 0;
LL A[502][502];
// Important for this vector's dimensions to be [502][502]
// and not [501][501], too (because e.g. imagine if we're
// at position 500 500 and we check south of that, which
// means we'd have to check the position 501 500, for both
// matrices, therefore the dimensions have to be least 502 502
// for this problem).
bool B[502][502];
std::queue<std::pair<US, US>> Q;


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (US j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


// This is still more like a Lee algorithm adapted to just fit
// this problem's requirements, but it's good enough I guess, eh.
void fill()
{
    while (!Q.empty())
    {
        std::pair<US, US> pos = Q.front();
        Q.pop();
        
        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dx[i];
            US new_col = pos.second + dy[i];

            if (A[new_line][new_col] == cur_nr_parcel && B[new_line][new_col] == 0)
            {
                A[new_line][new_col] = last_max_val + cur_nr_parcel;
                // Update the last maximum value (not hard to see we don't need
                // to check any condition or anything else, since the values of the
                // positions of the matrix always get higher with every element of
                // the queue that we go through).
                last_max_val = A[new_line][new_col];
                if (A[new_line][new_col] > P)
                {
                    P = A[new_line][new_col];
                }
                B[new_line][new_col] = 1;
                Q.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("sao1.in");
    fisierIN >> n >> m;
    border();
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    fisierIN.close();
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            if (B[i][j] == 0)
            {
                // 'last_max_val' always begins with A[i][j], which at that point
                // is in fact our "last maximum value" that we encountered.
                cur_nr_parcel = last_max_val = A[i][j];
                // In the case that a parcel has only one zone,
                // otherwise the output would just be 0.
                if (cur_nr_parcel > P)
                {
                    P = cur_nr_parcel;
                }
                // mark this zone as visited, since we also already
                // take into account if its fertility (i.e. just this
                // zone's/position's fertility) is higher than the
                // current maximum or not.
                B[i][j] = 1;
                Q.push({i, j});
                fill();
            }
        }
    }

    std::ofstream fisierOUT("sao1.out");
    fisierOUT << P;
    fisierOUT.close();
    return 0;
}


// The problem is that if you use recursion, you get a stack overflow
// exception due to relatively big dimensions for n and m (500, instead
// of the usual 100); maybe instead treat cases separately for every
// possible direction (of the 4), like in the official solution, if you
// want to (still) use recursion; I guess that that kind approach basically
// means that first, you only use the stack for valid directions to the NORTH
// of the initial one, then the stacks gets emptied, then you use it for valid
// directions to the EAST of the initial one and so on, and if the initial position
// doesn't have northern valid direction it just goes on and checks the next
// direction etc., which would explain why it would not overflow that way,
// at least for dimensions of this size...


// ID: #2741.