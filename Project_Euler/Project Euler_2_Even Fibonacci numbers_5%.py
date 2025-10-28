import time

start_time = time.time()


def fib(limit):
    """Returns the sum of the even Fibonacci numbers.

    The (even) Fibonacci numbers will NOT exceed 'limit'.
    We begin with '1' as the first term."""
    total_sum = 0
    first_term = 1
    second_term = 1
    # THIS is our even term, which should NOT exceed 'limit'.
    # It's also THE (only) term we add to our sum!
    third_term = first_term + second_term  # i.e. 2.

    while third_term <= limit:
        # Not hard to see why it's like this, especially
        # if you work it out a bit on a sheet of paper.
        total_sum += third_term
        first_term = second_term + third_term
        second_term = first_term + third_term
        third_term = first_term + second_term
    return total_sum


print(fib(4 * 10**6))

end_time = time.time()
print("This took", '{:0.9f}'.format(end_time - start_time), "seconds to execute.")


# Interesting aspects regarding the problem (and the Fibonacci sequence and the golden ratio and so on):
# Every third term in the Fibonacci sequence is always even (easily demonstrable) and every even term
# follows the recursive relation: E(n) = 4*E(n - 1) + E(n - 2) [where E(0) = 2, E(1) = 8, E(2) = 34 and so on].


#
# Answer: 4.613.732.
#
