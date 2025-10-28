import time
import math

start_time = time.time()


def factors(a):
    """Returns the non-trivial factors of a positive number 'a'."""
    # 2 gets automatically added on the initialisation
    # of the variable if it is a divisor of 'n'.
    if a == 1:
        return [1]
    if a == 4:
        return [2]
    divisors = [2, a // 2] if a % 2 == 0 else []
    for factor in range(3, int(math.sqrt(a)) + 1):
        if a % factor == 0:
            divisors.append(factor)
            # 'n' also needs to not be a perfect square for this.
            if factor * factor != a:
                divisors.append(a // factor)
    # We probably don't need this for this problem (perhaps).
    # divisors.sort()
    return divisors


# 'n' is 1000 because I figured the triangular number with >500
# divisors is bigger than the 1000th triangular number.

triangular_number, n = 1, 1000  # 1st triangular number.

# '499' because our function only returns the NON-trivial divisors;
# '<' because if the number of nontrivial factors is 499, then the
# number of ALL the factors is 501, which is exactly bigger than 500.
while len(factors(triangular_number)) < 499:
    triangular_number = (n * (n + 1)) // 2
    n += 1
print("The first triangular number with strictly more divisors than 500 is: ", end='')
print(triangular_number)

end_time = time.time()
print("This took", '{:0.9f}'.format(end_time - start_time), "seconds to execute.")


#
# Answer: 76.576.500.
#
