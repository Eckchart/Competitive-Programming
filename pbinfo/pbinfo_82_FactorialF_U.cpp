unsigned long long fact(unsigned short n)
{
    if (n == 0)
    {
        return 1;
    }
    else
    {
        return n * fact(n - 1);
    }
}


// ID: #896.