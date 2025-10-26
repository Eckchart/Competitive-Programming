#include <fstream>
#include <vector>
using namespace std;
short nr_disks;
vector<short> A = {'A'}, B = {'B'}, C = {'C'};


ofstream fout("hanoi.out");
void move(const short &nr_disks, vector<short> &source, vector<short> &target, vector<short> &aux)
{
    if (nr_disks > 0)
    {
        // Move n - 1 disks from source to aux, so they are out of the way.
        move(nr_disks - 1, source, aux, target);

        // Move the nth disk from source to target.
        target.emplace_back(source.back());
        source.pop_back();

        fout << (char)source[0] << "->" << (char)target[0] << "\n";

        // Move the n - 1 disks that we left on auxiliary onto target.
        move(nr_disks - 1, aux, target, source);
    }
}


int main()
{
    ifstream fin("hanoi.in");
    fin >> nr_disks;

    for (short i = nr_disks; i > 0; --i)
    {
        A.emplace_back(i);
    }

    fout << (1 << nr_disks) - 1 << "\n";

    // Initiate call from source A to target C with auxiliary B.
    move(nr_disks, A, C, B);
}

// Also see https://en.wikipedia.org/wiki/Tower_of_Hanoi.


// ID: #2527.