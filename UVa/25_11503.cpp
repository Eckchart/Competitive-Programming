#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;
using pii = pair<int, int>;
vector<int> parent, tree_size;


inline void make_set(const int &vertex)
{
    parent[vertex] = vertex;
    tree_size[vertex] = 1;
}


int find_leader(const int &vertex)
{
    if (parent[vertex] == vertex)
    {
        return vertex;
    }

    return parent[vertex] = find_leader(parent[vertex]);
}


void unite_sets(int &node1, int &node2)
{
    node1 = find_leader(node1);
    node2 = find_leader(node2);
    
    if (node1 != node2)
    {
        if (tree_size[node1] < tree_size[node2])
        {
            swap(node1, node2);
        }

        parent[node2] = node1;
        tree_size[node1] += tree_size[node2];
    }
    cout << tree_size[node1] << "\n";
}


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int F;
        cin >> F;
        parent.resize(2 * F + 1);
        tree_size.resize(2 * F + 1);
        int cur_last_person_key = 0;
        unordered_map<string, int> key;

        while (F--)
        {
            string person1, person2;
            cin >> person1 >> person2;

            if (!key[person1])
            {
                key[person1] = ++cur_last_person_key;
                make_set(key[person1]);
            }
            if (!key[person2])
            {
                key[person2] = ++cur_last_person_key;
                make_set(key[person2]);
            }

            unite_sets(key[person1], key[person2]);
        }
    }
}
