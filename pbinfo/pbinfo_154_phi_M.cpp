int Phi(int n)
{
    int result = n;
    int p = 2;
    while (p * p <= n)
    {
        if (n % p == 0)
        {
            while (n % p == 0)
            {
                n /= p;
            }
            result -= result / p;
        }
        ++p;
    }

    if (n > 1)
    {
        result -= result / n;
    }
    return result;
}


// ID: #2642.