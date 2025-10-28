import time

start_time = time.time()  # Execution time measuring.


def highest_prime_factor(n):
    """Calculates the biggest prime factor of a number 'n'."""
    cur_highest_factor = 2
    if n % 2 == 0:
        n //= 2
        while n % 2 == 0:
            n //= 2

    cur_factor = 3
    # If the current factor exceeds the square root of our current 'n',
    # then that means our current 'n' is itself prime, and more precisely,
    # the highest prime factor of our initial 'n' (which isn't hard to see).
    cur_max_factor = int(n**0.5)
    while n > 1 and cur_factor <= cur_max_factor:
        if n % cur_factor == 0:
            cur_highest_factor = cur_factor
            n //= cur_factor
            while n % cur_factor == 0:
                n //= cur_factor
            # Updating this, since 'n' itself (i.e. our threshold) has changed (decreased).
            cur_max_factor = int(n**0.5)
        # Adding only by 2, since we've taken care of the case where 'n'
        # would be divisible by 2, which is the only even prime. It is
        # possible that 2 could be `n`'s highest (prime) factor, if
        # 'n' is of the form 2**x, x > 0 and a positive integer.
        cur_factor += 2
    # Our factor has not exceeded its threshold, which means the initial
    # 'n' didn't have a prime factor greater than its square root.
    if n == 1:
        return cur_highest_factor
    # Our factor has exceeded its threshold, which means that the current 'n'
    # is prime, so we return it (whether it's the initial 'n', or an 'n' that
    # has been divided out by some (prime) factor and is now prime).
    else:
        return n


print("The largest prime factor of the number '600851475143' is: ", end='')
print(highest_prime_factor(600851475143), '.', sep='')

end_time = time.time()
print("This took", '{:0.9f}'.format(end_time - start_time), "seconds to execute.")

# We can (also) find out the divisors of a number if we know
# all (of) its prime factors.


#
# Answer: 6.857.
#
