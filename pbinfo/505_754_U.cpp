#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
ifstream cin("inordine1.in");
ofstream cout("inordine1.out");


struct Node
{
    int val;
    Node *ls, *rs;  // ls - left son, rs - right son.
} *root;


Node* make_btree()
{
    const auto cur_node = new Node;
    ::cin >> cur_node->val;
    cur_node->ls = cur_node->rs = NULL;
    if (!cur_node->val)
    {
        return cur_node;
    }
    cur_node->ls = make_btree();
    cur_node->rs = make_btree();
    return cur_node;
}


void inord(const Node* node)
{
    if (node->val)
    {
        inord(node->ls);
        ::cout << node->val << " ";
        inord(node->rs);
    }
}


int main()
{
    root = new Node;
    ::cin >> root->val;
    root->ls = root->rs = NULL;
        /* assert(root->val); */
    root->ls = make_btree();
    root->rs = make_btree();

    inord(root);
}


// Possibly very important note: we should probably delete all nodes of the binary
// tree we've just constructed so as to not get memory leaks or anything... (see
// official pbinfo solution ('stergeTot()' function!)).
