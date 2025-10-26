// 0 <= n <= 2*pow(10, 9)
unsigned long long TreiCifImp(unsigned long long n)
{
    unsigned short cifra_impara = 0;
    while (n != 0)
    {
        if ((n % 10) % 2 != 0) ++cifra_impara;
        /* Resetting after we have found
         * found an even digit, since the 
         * problem asks for CONSECUTIVE 
         * odd digits only.
         */
        else cifra_impara = 0;
        n /= 10;
    }
    /* We might have found FOUR or MORE consecutive
     * odd digits, but that does not really matter,
     * since we needed at least three, but nonetheless,
     * for that reason, we make it ">= 3" and not "== 3".
     */ 
    if (cifra_impara >= 3) return 1;
    else return 0;
}


// ID: #2859.