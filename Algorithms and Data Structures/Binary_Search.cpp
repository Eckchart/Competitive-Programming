// We've got:
// a vector 'V[]' with 'n' elements, indexed from 1 to 'n',
// *ordered ascendingly (if that's a word)*;
// the value we are searching for is 'x';
// we will output `x`'s index (i.e. 'pos')
// if 'x' is in the vector, otherwise 0.
using ULL = unsigned long long;


const ULL n = 1000000;  // just an example value.
ULL V[n];


ULL binary_search(ULL x)
{
    ULL beg = 1, end = n, pos = 0, middle;
    // i.e. while (beg < end && pos == 0)
    while (beg <= end && !pos)
    {
        middle = (beg + end) / 2;
        if (V[middle] == x)
        {
            pos = middle;
        }
        else
        {
            if (V[middle] < x)
            {
                beg = middle + 1;
            }
            else
            {
                end = middle - 1;
            }
        }
    }
    return pos;
}



// You also have this if you want to check e.g. if 'x' is in 'V[]'
// or something.
ULL binary_search2(ULL x)
{
    ULL beg = 1, end = n, middle;
    while (beg <= end)
    {
        middle = (beg + end) / 2;
        if (V[middle] < x)
        {
            beg = middle + 1;
        }
        else
        {
            end = middle - 1;
        }
    }
    if (V[beg] == x)
    {
        // 'x' appears in the vector, and its index is 'beg',
        // index beginning from 1.
    }
    else
    {
        // 'x' doesn't appear in the vector (i.e. V[beg] > x).
    }
}



/*
v[] = {1, 2, 3, 4, 5, 6, 7, 8},
searching for 5:

end = middle - 1, beg = middle + 1:
beg = 1, end = 8
mid = 4
beg = 5, end = 8
mid = 6
beg = 5, end = 5
mid = 5

end = middle - 1, beg = middle:
beg = 1, end = 8
mid = 4
beg = 4, end = 8
mid = 6
beg = 4, end = 5
mid = 4
beg = 5, end = 5
mid = 5

end = middle, beg = middle + 1:
beg = 1, end = 8
mid = 4
beg = 5, end = 8
mid = 6
beg = 5, end = 6
mid = 5

end = middle, beg = middle:
beg = 1, end = 8
mid = 4
beg = 4, end = 8
mid = 6
beg = 4, end = 6
mid = 5
*/