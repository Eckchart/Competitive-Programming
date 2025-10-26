#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;
const short MAX_NR_NODES = 5e3;
// For why we need '2 * MAX_NR_NODES' positions (i.e. from 1 to 10^4 inclusive),
// consider the following possible input:
/* 5
 * 1 2 1
 * 3 4 1
 * 5 6 1
 * 7 8 1
 * 9 10 2
 */
// As you can see, even though N is 5, you'll need 2 * N indices, since
// every entry/query "introduces" two new nodes, never encountered before.
// Thus, for maximum N of 5.000, the maximum encountered nodes will be 10^4!
vector<short> parent(2 * MAX_NR_NODES + 1), tree_size(2 * MAX_NR_NODES + 1);
// pos[x] -> the actual position we assigned to some node x, i.e.
// we will treat node x as being node pos[x] in our program.
unordered_map<int, short> pos;
short max_pos;


inline void get_next(const int &given_node)
{
    pos[given_node] = max_pos++ + 1;
}


inline void make_set(const short &node)
{
    parent[node] = node;
    tree_size[node] = 1;
}


short find_root(const short &vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }
    return parent[vertex] = find_root(parent[vertex]);
}


void unite_sets(short &node1, short &node2)
{
    node1 = find_root(node1);
    node2 = find_root(node2);

    if (node1 != node2)
    {
        if (tree_size[node1] < tree_size[node2])
        {
            swap(node1, node2);
        }
        
        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
    }
}


bool is_in_same_CC(short &node1, short &node2)
{
    return find_root(node1) == find_root(node2);
}


int main()
{
    ifstream fin("entries.in");

    short nr_entries;
    fin >> nr_entries;

    ofstream fout("entries.out");
    while (nr_entries--)
    {
        short command;
        int i, j;
        fin >> i >> j >> command;
        
        // Or 'if (!parent[pos[i]])', but this version seems simpler; in any case,
        // 'if (!parent[i])' appears to be simply wrong; debug sample test to see
        // why.
        if (!pos[i])
        {
            get_next(i);
            make_set(pos[i]);
        }
        // Or 'if (!parent[pos[j]])', but this version seems simpler; in any case,
        // 'if (!parent[j])' appears to be simply wrong; debug sample test to see
        // why.
        if (!pos[j])
        {
            get_next(j);
            make_set(pos[j]);
        }

        switch (command)
        {
        case 1:
            unite_sets(pos[i], pos[j]);
            break;

        default:
            fout << is_in_same_CC(pos[i], pos[j]) << "\n";
        }
    }
}


// ID: #3235.
