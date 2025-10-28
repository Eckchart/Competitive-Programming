#include <iostream>
#include <vector>
using namespace std;
int N;
vector<int> disks = {0};


int solve(const int &nr_disks, const int &source_nr, const int &target_nr, const int &auxiliary_nr)
{
    if (nr_disks == 0)  // base case
    {
        return 0;
    }

    // If largest disk hasn't been moved, we first move the n - 1 disks to an auxiliary peg,
    // in order to make possible to move the largest disk; more specifically, we calculate the
    // *number of moves needed* in order to move the n - 1 disks to an auxiliary peg.
    if (disks[nr_disks] == source_nr)
    {
        return solve(nr_disks - 1, source_nr, auxiliary_nr, target_nr);
    }
    // If the current *largest* (this seems very important!) disk (i.e. the largest
    // disk which *hadn't been moved to the target position yet*) has (notice the implying
    // of a past action by 'has', which means that if we enter this, it is *precisely* like if
    // we moved the smaller n - 1 disks onto some auxiliary peg (2^(n - 1) - 1 moves required to
    // do so) *and then* moved the remaining (largest) disk onto the target peg (only one move
    // required to do so), thus doing 2^(n - 1) moves in total to have moved this current largest
    // disk to its current target position). Obviously, what we'll do next is what we'd do next
    // in the classic (optimal) algorithm: move the n - 1 disks from the auxiliary peg to the
    // target peg.
    if (disks[nr_disks] == target_nr)
    {
        return (1 << (nr_disks - 1)) + solve(nr_disks - 1, auxiliary_nr, target_nr, source_nr);
    }

    // No solution.
    cout << -1;
    exit(0);
}


int main()
{
    cin.sync_with_stdio(0);

    cin >> N;
    for (int i = 0; i < N; ++i)
    {
        int peg;
        cin >> peg;

        disks.emplace_back(peg);
    }

    cout << solve(N, 1, 2, 3);
}
