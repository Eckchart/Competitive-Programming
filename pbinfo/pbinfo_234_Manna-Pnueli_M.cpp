unsigned short mp(unsigned short x)
{
    if (x < 12)
    {
        return mp(mp(x + 2));
    }
    else
    {
        return x - 1;
    }
}


// ID: #828.