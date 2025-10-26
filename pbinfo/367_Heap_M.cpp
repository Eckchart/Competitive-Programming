#include <fstream>
#include <iostream>
#include <algorithm>
using namespace std;
const int MAX_SIZE = 25e4;
int Heap[MAX_SIZE + 2];
int last_index = 0;


inline int parent(const int node)
{
    return node / 2;
}


inline int left_child(const int node)
{
    return 2 * node;
}


inline int right_child(const int node)
{
    return 2 * node + 1;
}


inline int get_max_elem()
{
    return Heap[1];
}


// Percolate = Promote
void Percolate(int node)
{
    while (node > 1 && Heap[node] > Heap[parent(node)])
    {
        swap(Heap[node], Heap[parent(node)]);
        node = parent(node);
    }
}


// Sift = Retrograde
void Sift(int node)
{
    int max_child = max(Heap[left_child(node)], Heap[right_child(node)]);
    // First condition is actually important, since we also have to check
    // boundaries the *first* time we do a retrogradation, since we don't
    // have our 'if' to do that the *first* time.
    // If we don't do boundary checks by using 'node * 2 <= last_index' and
    // 'node * 2 > last_index', then to make sure it still works correctly,
    // we'll need to replace the first two (*logical*) lines of the 'Delete()'
    // function with 'Heap[node] = Heap[last_index]' and after that,
    // 'Heap[last_index--] = 0'; if you work it out a little bit, you can see
    // that that is because, say for example we have 'last_index' = 11, and
    // 'node' = 6, however, the last nonzero element of 'Heap' isn't actually
    // the one with 'last_index' = 11, because we previously deleted other elements
    // in the 'Heap' (but didn't mark them as zero or anything, as stated above,
    // we just lowered the array's 'last_index' by 1). Since it is clear that
    // 'node' <= last_index, we will be getting the maximum child of the node, and use
    // that to sift 'node' one more level down, *ALL* of this being done even if
    // (in this case) the children of 'node' are supposed to have been deleted.
    // I resolve this by comparing 'node * 2 <= last_index' (i.e. if current node
    // has any children at all (it's obviously fine for us to continue with the
    // algorithm if 'node' has only one children as well)) in the 'while', or
    // 'node * 2 > last_index' in the 'if' (thus they're both equivalent), and
    // *NOT* the other way/solution because we'll need twice the memory for that,
    // i.e. an array of size ~(5e5 + 1), otherwise we'd access indices of the array
    // which don't exist, thus getting U.B. :)
    while (node * 2 <= last_index && Heap[node] < max_child)
    {
        if (max_child == Heap[left_child(node)])
        {
            swap(Heap[node], Heap[left_child(node)]);
            node = left_child(node);
        }
        else
        {
            swap(Heap[node], Heap[right_child(node)]);
            node = right_child(node);
        }

        if (node * 2 > last_index)
        {
            return;
        }

        max_child = max(Heap[left_child(node)], Heap[right_child(node)]);
    }
}


void Insert(const int &nr)
{
    Heap[++last_index] = nr;
    Percolate(last_index);
}


void Delete(const int &node)
{
    Heap[node] = Heap[last_index--];

    // First condition needed for cases where node = 1 (in our problem,
    // this is every case), because node 0 is always zero and doesn't count
    // as part of the tree, so we need to take care of such particular case.
    if (node > 1 && Heap[node] > Heap[parent(node)])
    {
        Percolate(node);
    }
    else
    {
        // Yes it's fine if we enter this but have a case like
        // Heap[max_child(node)] <= Heap[node] <= Heap[parent(node)].
        Sift(node);
    }
}


int main()
{
    ifstream fin("heap.in");
    int m;
    fin >> m;
    
    ofstream fout("heap.out");
    while (m--)
    {
        short choice;
        
        fin >> choice;

        switch (choice)
        {
        case 1:
            int nr;
            fin >> nr;
            Insert(nr);

            break;

        default:
            fout << get_max_elem() << "\n";
            Delete(1);
        }
    }
}


// See https://www.infoarena.ro/heapuri.


// ID: #1855.
