int SC(char s[])
{
    if (s[0] != 0)
    {
        if (s[0] >= '0' && s[0] <= '9')
        {
            return s[0] - '0' + SC(s + 1);
        }
        else
        {
            return SC(s + 1);
        }
    }
    // We basically reach this if we have reached the end
    // of the current string, which means (I suppose)
    // that there's nothing to add anymore (i.e. the current
    // stack for this current string "ends" here, after
    // that it goes on to empty itself, gradually, thereafter
    // returning the result (what we're looking for)).

    // An explicit 'else' might make this a bit more understandable.
    else
    {
        return 0;
    }
}

// Note: might want to research more about doing 's + q' for
// an integer 'q' and a char[] 's'...


// ID: #2730.