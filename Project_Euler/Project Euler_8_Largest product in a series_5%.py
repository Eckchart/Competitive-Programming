import time

start_time = time.time()


def there_is_zero(a, b, c):
    """Checks if there ARE ANY zeroes in the interval [a, b) of the string 'c'.

    The string must only be composed of numbers, else it gives an error."""
    return not all(int(c[q]) for q in range(a, b))


def first_zero(a, b, c):
    """Returns the INDEX of the FIRST zero found in the interval [a, b) of the string 'c'."""
    for q in range(a, b):
        if c[q] == '0':
            return q


# The 1000-digit number given by the problem.
given_number = '''73167176531330624919225119674426574742355349194934\
96983520312774506326239578318016984801869478851843\
85861560789112949495459501737958331952853208805511\
12540698747158523863050715693290963295227443043557\
66896648950445244523161731856403098711121722383113\
62229893423380308135336276614282806444486645238749\
30358907296290491560440772390713810515859307960866\
70172427121883998797908792274921901699720888093776\
65727333001053367881220235421809751254540594752243\
52584907711670556013604839586446706324415722155397\
53697817977846174064955149290862569321978468622482\
83972241375657056057490261407972968652414535100474\
82166370484403199890008895243450658541227588666881\
16427171479924442928230863465674813919123162824586\
17866458359124566529476545682848912883142607690042\
24219022671055626321111109370544217506941658960408\
07198403850962455444362981230987879927244284909188\
84580156166097919133875499200524063689912560717606\
05886116467109405077541002256983155200055935729725\
71636269561882670428252483600823257530420752963450'''

# 'requested_number_digits' - The problem requested that we multiply *13* adjacent digits;
# 'current_index' - We firstly begin at 0
# (i.e. the first digit of the 'given_number';
# 'current_product' - Setting this to 1 since it's the neutral element
# of the multiplication operation (0 would just make everything zero);
# using it for multiplying 'requested_number_digits' adjoined digits and
# checking if that product is bigger or not than the last biggest one.
requested_number_digits, current_index, current_product = 13, 0, 1
largest_product = 1  # The output variable per se, initially set to 1.

while current_index <= len(given_number):
    try:
        if there_is_zero(current_index, current_index + requested_number_digits,
                         given_number):
            # If there is a zero between the interval,
            # we go to the index right after the zero's.
            current_index = (
                        first_zero(current_index, current_index +
                                   requested_number_digits, given_number) + 1
            )
            # And then continue to the next iteration.
            continue
        else:
            for k in range(current_index, current_index + requested_number_digits):
                # Multiplying the digits in the respective interval.
                current_product *= int(given_number[k])
            # If the obtained product is bigger than the last biggest one,
            # we make it the *CURRENT* largest product.
            if current_product > largest_product:
                largest_product = current_product
            # If there are no zeroes after 'current_index +
            # requested_number_digits', we increment the 'current_index'
            # by one, and see what the next product gives us.
            if not there_is_zero(current_index + 1, current_index + 1 +
                                 requested_number_digits, given_number):
                current_index += 1
            # Otherwise, until we find an interval of AT LEAST
            # 'requested_number_digits' (which is 13 in the
            # given case) digits with NO zeroes in it, we make
            # the 'current_index' 1 bigger than the index of
            # the FIRST zero found in the respective interval
            # and also afterwards check if there will STILL be
            # AT LEAST a zero in that new interval and so on.
            else:
                while there_is_zero(current_index + 1, current_index + 1 +
                                    requested_number_digits, given_number):
                    current_index = (
                        first_zero(current_index + 1, current_index + 1 +
                                   requested_number_digits, given_number) + 1
                    )
    # When we get 'current_index + requested_number_digits' to
    # ~10'requested_number_digits' (concatenated) (~1013 in the
    # given case), this is how we exit out of the while loop.
    except IndexError:
        break
    current_product = 1  # Resetting.

print("The greatest product is: ", largest_product, '.', sep='')

end_time = time.time()
print("This took", '{:0.9f}'.format(end_time - start_time), "seconds to execute.")


#
# Answer: 23.514.624.000.
#
