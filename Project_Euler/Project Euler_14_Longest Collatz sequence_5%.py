import time

start_time = time.time()


def nr_collatz_terms(n):
    """Returns the number of terms a number 'n' has in the Collatz sequence.

    The starting number and 1 are also counted."""
    # 'nr' is 2 since we include the initial number by default
    # (1 just gets counted in the 'while' loop).
    # If 'n' is 1, we simply return 1, since there's only 1 term
    # in that sequence (1).
    if n == 1:
        return 1
    nr = 1
    while n != 1:
        n = n // 2 if n % 2 == 0 else 3 * n + 1
        nr += 1
    return nr


# This will represent the number of terms in the
# Collatz sequence our current number has.
max_nr_terms = False
# This will represent the number that has the current
# highest number of terms in the Collatz sequence.
desired_nr = True
for cur_nr in range(1, 10**6 + 1):  # Only up to 1 million (as per the problem's request)
    cur_nr_terms = nr_collatz_terms(cur_nr)
    if cur_nr_terms > 525:
        print(cur_nr_terms)
    # If 'max_nr_terms' == False or the current nr of terms
    # is higher than the current highest nr of terms.
    if not max_nr_terms or cur_nr_terms > max_nr_terms:
        max_nr_terms = cur_nr_terms
        desired_nr = cur_nr

# The number of terms is '525', btw.
print("The number under 1 million which has the most "
      "number of terms in the Collatz sequence is:\n", desired_nr, sep='')

end_time = time.time()
print(f"\nThis took {end_time - start_time} seconds to execute.")


#
# Answer: 837.799.
#
