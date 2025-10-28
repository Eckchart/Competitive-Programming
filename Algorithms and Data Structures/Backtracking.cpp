// This is basically a template for the backtracking algorithm,
// which can be completed (used) to solve a lot of (if not all)
// problems involving the backtracking algorithm.
// See this for more info:
// 'https://www.pbinfo.ro/?pagina=articole&subpagina=afisare&id=16597'

// We take into consideration the following *external* conditions:
// x[k] = [A, B] (i.e. takes values from 'A' to 'B') for k = [1, n]
// (i.e. takes values from '1' to 'n').
// In problems, 'A' and 'B' will have values specific to the problem. 


int x[10], n;
int A, B;


bool is_solution(int k)
{
    // x[k] verifies (the) internal conditions.
    // (also) verify if x[] (i.e. *ALL* the *current* elements
    // of the vector x[]) represents a final solution.
    return true;  // or false, accordingly.
}


bool is_ok(int k)
{
    // verify (*only*) internal conditions
    return true;  // or false, accordingly.
}



void display(int k)
{
    // display(show)/process the current final solution.
}



void back(int k)
{
    for (int i = A; i <= B; ++i)
    {
        x[k] = i;
        if (is_ok(k))
        {
            if (is_solution(k))
            {
                display(k);
            }
            else
            {
                back(k + 1);
            }
        }
    }
}


int main()
{
    back(1);
    return 0;
}
