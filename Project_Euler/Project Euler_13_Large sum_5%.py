import time

start_time = time.time()


def string_add(a, b):
    """Adds, digit by digit, two numbers together."""
    s, remainder = '', 0
    # Padding (Leading) zeroes.
    if len(a) > len(b):
        b = '0' * (len(a) - len(b)) + b
    elif len(b) > len(a):
        a = '0' * (len(b) - len(a)) + a
    for i in range(len(a) - 1, -1, -1):
        if i != 0:
            s += str((int(a[i]) + int(b[i]) + remainder) % 10)
        if int(a[i]) + int(b[i]) + remainder > 9:
            if i == 0:  # int(a[0]) + int(b[0]) + remainder IS higher than 9 if we get here.
                s += str(int(a[0]) + int(b[0]) + remainder)[::-1]
            remainder = 1
        elif i == 0:
            s += str(int(a[0]) + int(b[0]) + remainder)
        else:
            remainder = 0
    return s[::-1]


with open("100_50-digit numbers_13.txt", 'r') as fileIN:
    str_sum = fileIN.readline().strip()
    # 'cur_nr' means every line of the file (including the `'\n'` at the end).
    for cur_nr in fileIN:
        str_sum = string_add(str_sum, cur_nr.strip())

# First ten digits of the number only.
print(str_sum[:10])

end_time = time.time()
print(f"This took {end_time - start_time} seconds to execute.")


#
# Answer: 5.537.376.230.
#
