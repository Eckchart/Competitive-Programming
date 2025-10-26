#include <cstdio>  // getc() (although pbinfo doesn't require it)
#include <iostream>  // std::cout


void sumdif()
{
    int rez = 0, a, b, c;
    if (a = getc(stdin), b = getc(stdin), c = getc(stdin))\
    if (rez = a - '0' + (44 - b) * (c - '0'))\
    if (std::cout << rez){}
}


// Note: it also gives 100 points if you don't use 'rez',
// although I reckon it would be better to just leave the
// most correct solution, i.e. in this case the one that
// respects and leaves the template of the function (does not
// modify it).

// Note2: fgetc() and getc() are very similar, although I
// think getc() would probably be better in this case.


// ID: #3171.