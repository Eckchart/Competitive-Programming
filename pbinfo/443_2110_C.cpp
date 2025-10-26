#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_NODES = 1e3;
bool is_adj[MAX_NR_NODES + 1][MAX_NR_NODES + 1];
vector<int> idx_SCC;
vector<bool> was_visited[2];


enum { NON_TRANS, TRANS };


void dfs(int vertex, const int NR_NODES, const bool transposed)
{
    was_visited[transposed][vertex] = 1;

    for (int cand_adj_node = 1; cand_adj_node <= NR_NODES; ++cand_adj_node)
    {
        if (was_visited[transposed][cand_adj_node])
        {
            continue;
        }
        
        if (transposed && is_adj[cand_adj_node][vertex])
        {
            dfs(cand_adj_node, NR_NODES, transposed);
        }
        else if (!transposed && is_adj[vertex][cand_adj_node])
        {
            dfs(cand_adj_node, NR_NODES, transposed);
        }
    }
}


const vector<bool> Plus_Minus(const int NR_NODES)
{
    was_visited[NON_TRANS].resize(NR_NODES + 1), was_visited[TRANS].resize(NR_NODES + 1);
    int idx_last_SCC = 0;
    vector<bool> was_added(NR_NODES + 1);
    for (int node = 1; node <= NR_NODES; ++node)
    {
        if (idx_SCC[node] == -1)
        {
            dfs(node, NR_NODES, NON_TRANS), dfs(node, NR_NODES, TRANS);

            int cnt_added = 0, last_added;
            for (int cand_SCC_node = 1; cand_SCC_node <= NR_NODES; ++cand_SCC_node)
            {
                if (was_visited[NON_TRANS][cand_SCC_node] && was_visited[TRANS][cand_SCC_node])
                {
                    idx_SCC[cand_SCC_node] = idx_last_SCC;
                    was_added[last_added = cand_SCC_node] = true;
                    ++cnt_added;
                }
            }
            if (cnt_added == 1 && !is_adj[last_added][last_added])
            {
                was_added[last_added] = false;
            }

            ++idx_last_SCC;
            was_visited[NON_TRANS].assign(NR_NODES + 1, 0), was_visited[TRANS].assign(NR_NODES + 1, 0);
        }
    }

    return was_added;
}


int main()
{
    ifstream cin("vot.in");
    ofstream cout("vot.out");

    int n;
    cin >> n;

    for (int voter = 1; voter <= n; ++voter)
    {
        int votee;
        cin >> votee;

        is_adj[voter][votee] = true;
    }

    idx_SCC.resize(n + 1, -1);
    vector<bool> was_added(move(Plus_Minus(n)));

    cout << count(begin(was_added), end(was_added), 1) << "\n";
    for (int student = 1; student <= n; ++student)
    {
        if (was_added[student])
        {
            cout << student << " ";
        }
    }
}


// Just have to print all nodes belonging to an SCC with an exception to isolated nodes,
// unless there is a loop which contains that node (in which case it won't be considered "isolated"
// anymore, either).


// Another solution (much easier to code, but probably harder to notice and to see that
// it would be correct as well) (not 100% sure why it should be correct, but I got the
// gist of it, I guess):

/*

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("vot.in");
    ofstream cout("vot.out");

    int n;
    cin >> n;

    vector<int> nr_votes(n + 1), voted(n + 1);
    for (int student_voter = 1; student_voter <= n; ++student_voter)
    {
        int student_votee;
        cin >> student_votee;

        ++nr_votes[student_votee];
        voted[student_voter] = student_votee;
    }

    int max_group_size{n};
    stack<int> unvoted_students;  // this can also be a queue/deque/vector etc., doesn't matter
    for (int student = 1; student <= n; ++student)
    {
        if (nr_votes[student] == 0)
        {
            unvoted_students.emplace(student);
            --max_group_size;
        }
    }

    while (!unvoted_students.empty())
    {
        const int cur_unvoted_student = unvoted_students.top();
        unvoted_students.pop();

        if (--nr_votes[voted[cur_unvoted_student]] == 0)
        {
            unvoted_students.emplace(voted[cur_unvoted_student]);
            --max_group_size;
        }
    }

    cout << max_group_size << "\n";
    for (int student = 1; student <= n; ++student)
    {
        if (nr_votes[student])
        {
            cout << student << " ";
        }
    }
}

*/