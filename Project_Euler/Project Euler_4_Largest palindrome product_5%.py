import time

start_time = time.time()  # Execution time measuring.


def divisors_appended(n):
    """Returns a list with ONLY the BIGGEST TWO THREE-DIGIT divisors of a number n.

    If there aren't ANY THREE-DIGIT divisors or ONLY ONE, it returns an empty list."""
    list_divisors = []
    for i in range(100, 1000):
        if n % i == 0:
            list_divisors.append(i)
    while len(list_divisors) != 2:
        try:
            del list_divisors[0]
        except IndexError:
            break
    return list_divisors


a, b, c = 9, 9, 9
the_number = int(str(a) + str(b) + 2*str(c) + str(b) + str(a))

# Arbitrary bound set, since I figured there would be a biggest palindromic number bigger than 7*10**5.
while the_number > 7*10**5:
    # Using try-except since the list might be empty;
    # if it is, it continues to the next number.
    try:
        x = divisors_appended(the_number)[0]
        y = divisors_appended(the_number)[1]
    except IndexError:
        c -= 1
        # Using 'abs' because a string like "88-1-188" raises an exception.
        the_number = int(str(a) + str(abs(b)) + 2*str(abs(c)) + str(abs(b)) + str(a))
        if c == -1:
            b -= 1
            c = 9
            the_number = int(str(a) + str(abs(b)) + 2*str(abs(c)) + str(abs(b)) + str(a))
        if b == - 1:
            a -= 1
            b = 9
            c = 9
            the_number = int(str(a) + str(b) + 2*str(c) + str(b) + str(a))
        continue
    if x*y == the_number:
        print("The factors are: ", x, ', ', y, "\nThe palindromic number is: ", the_number, '.', sep='')
        # So that when we'll have found the largest palindromic number,
        # we stop, since that number only is all we needed.
        break
    else:
        c -= 1
        # Using 'abs' because a string like "88-1-188" raises an exception.
        the_number = int(str(a) + str(abs(b)) + 2*str(abs(c)) + str(abs(b)) + str(a))
        if c == -1:
            b -= 1
            c = 9
            the_number = int(str(a) + str(abs(b)) + 2*str(abs(c)) + str(abs(b)) + str(a))
        if b == - 1:
            a -= 1
            b = 9
            c = 9
            the_number = int(str(a) + str(b) + 2*str(c) + str(b) + str(a))


end_time = time.time()  # Execution time measuring.
# Only printing the first 9 decimals.
print("This took", '{:0.9f}'.format(end_time - start_time), "seconds to execute.")


#
# Answer: 906.609.
#
