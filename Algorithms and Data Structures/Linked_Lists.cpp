// SINLGY-LINKED LIST:

#include <iostream>


struct Node
{
    int info;
    Node *next;
};


// Add an element at the end of the list.
// (could also name this push_back(), perhaps)
void add_end(Node* &first, int val);
// Add an element at the beginning of the list.
// (could also name this push_front(), perhaps)
void add_beg(Node* &first, int val);
// Traverse (i.e. go through) the list.
void traverse(Node* first);
/** 
 * @brief: Delete node/element.
 * @param first: represents the first element of the list.
 * @param p: represents the node *previous to* the one we want to delete.
 */
void del(Node *first, Node *p);
/**
 * @brief: Insert node/element.
 * @param first: represents the first element of the list.
 * @param p: represents the node *previous to* the one we'll insert.
 * @param val: represents the value the inserted node will have.
 */
void insert(Node* &first, Node* p, int val);


int main()
{
    int q =12;
    int *a = new int;
    a = &q;
    std::cout <<  a;
    delete a;
    std::cout << "\n" << a << "\n";
    
    // Node *first = NULL;
    // Node *p = new Node;
    // p->info = 12;
    // p->next = NULL;
}


void add_end(Node* &first, int val)
{
    // create new node (i.e. the last node/element)
    Node *q = new Node;
    q->info = val;
    q->next = NULL;
    // add the new node at the end of list

    // if the list is empty
    if (first == NULL)
    {
        // I reckon this is also why we pass 'first' by
        // reference as well.
        first = q;
    }
    // else if list is not empty
    else
    {
        Node *t = first;
        // search for last element
        while (t->next != NULL)
        {
            t = t->next;
        }
        // make given val the last element
        t->next = q;
    }
}


void add_beg(Node* &first, int val)
{
    // Create new node.
    Node *t = new Node;
    t->info = val;
    // Place created node *before* the *current* first element.
    t->next = first;
    // First element is now 't', the newly created node.
    // We can assign it by just a simple 'equal' operation because
    // both of them are pointers of type 'Node').
    // This assignment is also why 'first' is passed by reference.
    first = t;
}


void traverse(Node* first)
{
    Node *p = first;
    while (p != NULL)
    {
        // do stuff with current node/element (p->info)

        // go to next element/node
        p = p->next;
    }
}


void del(Node *first, Node *p)
{
    // If the element we want to delete is the first element.
    if (p == first)
    {
        Node *t = first;
        first = first->next;
        delete t;
    }
    else  // otherwise...
    {
        // We want to delete the element AFTER 'p',
        // i.e. we want to delete p->next.
        Node *t = p->next;
        p->next = t->next;
        delete t;
    }
}


void insert(Node* &first, Node* p, int val)
{
    Node *t = new Node;
    t->info = val;

    // If the node we want to insert is previous (i.e. before) [to] the first node.
    if (p == first)
    {
        t->next = first;
        first = t;
    }
    else  // otherwise...
    {
        t->next = p->next;
        p->next = t;
    }
}
