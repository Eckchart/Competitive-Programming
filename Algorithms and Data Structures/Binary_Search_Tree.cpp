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
int n, x;
ifstream f("input.txt");
ofstream g("output.txt");


struct Nod
{
    int nod;
    Nod *st, *dr, *tata;
} *rad;


void inord(Nod* &cur_nod)
{
    if (cur_nod)
    {
        inord(cur_nod->st);
        cout << cur_nod->nod << " ";
        inord(cur_nod->dr);
    }
}


void creare()
{
    f >> n >> x;
    rad = new Nod;
    rad->nod = x;
    rad->st = rad->dr = rad->tata = NULL;
    for (int i = 1; i < n; ++i)
    {
        f >> x;
        
        Nod *p, *q;
        p = rad;
        while (p)
        {
            q = p;
            p = x < p->nod ? p->st : p->dr;
        }
        p = new Nod;
        p->nod = x;
        p->st = p->dr = NULL;
        p->tata = q;
        if (x < q->nod)
        {
            q->st = p;
        }
        else
        {
            q->dr = p;
        }
    }
}


void calcul(int x)
{
    auto p = rad;
    while (p->nod != x)
    {
        if (p->nod < x)
        {
            p = p->dr;
        }
        else
        {
            p = p->st;
        }
    }
    if (p->dr != NULL)
    {
        p = p->dr;
        while (p->st != NULL)
        {
            p = p->st;
        }
        g << p->nod << "\n";
    }
    else
    {
        auto q = p->tata;
        if (p == q->st)
        {
            g << q->nod << "\n";
        }
        else
        {
            while (q != NULL && p == q->dr)
            {
                p = q;
                q = p->tata;
            }
            if (q != NULL)
            {
                g << q->nod << "\n";
            }
            else
            {
                g << "-1\n"; // sau infinit
            }
        }
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    creare();
    int m;
    f >> m;
    while (m--)
    {
        int x;
        f >> x;
        calcul(x);
    }
}
