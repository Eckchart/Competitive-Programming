import time

start_time = time.time()


with open("grid_11.txt", 'r') as fileIN:
    all_values = fileIN.read()
    all_values = all_values.replace(' ', '')

current_product = largest_product = 1
# Note: 'int('0*digit*') automatically removes the
# zero and converts the number to an integer.
# We do not care about the index 819 (the last
# index, which is the character '\n'), so we only
# go to the START (which is the digit '4')
# of the last number (which is 48).
for i in range(0, 818, 2):
    # Continuing to the next ACTUAL number if the
    # next character is '\n' (although it still
    # is quite important and pretty useful
    # if we do leave it in the grid).
    if all_values[i] == '\n':
        i += 1

    # UP.
    # '40 * 3': the first three rows;
    # '+ 3': we also have to take in
    # account the '\n' character at
    # the end of each row;
    # '>=' because the index '40 * 3 + 3'
    # begins exactly at the first character
    # of the fourth line, and thus, the first
    # number that we do have to take into account.
    if i >= 40 * 3 + 3:
        # Subtracting by 41 to go to the number ABOVE the current one.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i - 41:i - 39]) *
            int(all_values[i - 82:i - 80]) *
            int(all_values[i - 123:i - 121])
        )
    if current_product > largest_product:
        largest_product = current_product

    # DOWN.
    # '- 41 * 3': smaller than the last three rows,
    # including the '\n' character of the fourth last row;
    # 'len(all_values) - 1': last index is 819 (i.e.
    # 'len(all_values) - 1'), and we subtract FROM the last index;
    # '<': the right part equals 695, and the index of that number
    # is the digit 6, but we don't need to go that far, because we
    # only need to go up to the beginning of the number, whose digit
    # is 3, and that will be enough for that last number to be taken into account.
    if i < len(all_values) - 1 - 41 * 3:
        # Adding 41 to go exactly to number BENEATH the current one.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i + 41:i + 43]) *
            int(all_values[i + 82:i + 84]) *
            int(all_values[i + 123:i + 125])
        )
    if current_product > largest_product:
        largest_product = current_product

    # LEFT.
    # 'i % 41': so that it applies to every column;
    # '>= 6': so that it only applies for numbers
    # which do have AT LEAST 3 adjoined numbers to their LEFT.
    if i % 41 >= 6:
        # Subtracting by 2 to go exactly to the
        # PREVIOUS number of the current one.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i - 2:i]) *
            int(all_values[i - 4:i - 2]) *
            int(all_values[i - 6:i - 4])
        )
    if current_product > largest_product:
        largest_product = current_product

    # RIGHT.
    # 'i % 41': so that it applies to every column;
    # '< 32': can't be the index of a number that hasn't
    # got AT LEAST three other numbers to its RIGHT.
    if i % 41 < 32:
        # Adding 2 to go exactly to the next number
        # (i.e. the number to the RIGHT of the current one).
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i + 2:i + 4]) *
            int(all_values[i + 4:i + 6]) *
            int(all_values[i + 6:i + 8])
        )
    if current_product > largest_product:
        largest_product = current_product

    # DIAGONALLY - UPWARDS, LEFT.
    # 'i % 41': so that it applies to every column;
    # '>= 6': must have AT LEAST THREE OTHER numbers to its left;
    # '40 * 3': the first three rows;
    # '+ 3': we also have to take in
    # account the '\n' character at
    # the end of each row;
    # '>=' because the index '40 * 3 + 3'
    # begins exactly at the first character
    # of the fourth line, and thus, the first
    # number that we do have to take into account.
    if i % 41 >= 6 and i >= 40 * 3 + 3:
        # Subtracting by 41 because we need the number
        # above the current one; also subtracting by 2 because we need
        # the number BEFORE the one above that current one.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i - 41 - 2:i - 39 - 2]) *
            int(all_values[i - 82 - 4:i - 80 - 4]) *
            int(all_values[i - 123 - 6:i - 121 - 6])
        )
    if current_product > largest_product:
        largest_product = current_product

    # DIAGONALLY - UPWARDS, RIGHT.
    # 'i % 41': so that it applies to every column;
    # '< 32': can't be the index of a number that hasn't
    # got AT LEAST three other numbers to its RIGHT;
    # '40 * 3': the first three rows;
    # '+ 3': we also have to take in
    # account the '\n' character at
    # the end of each row;
    # '>=' because the index '40 * 3 + 3'
    # begins exactly at the first character
    # of the fourth line, and thus, the first
    # number that we do have to take into account.
    if i % 41 < 32 and i >= 40 * 3 + 3:
        # Subtracting by 41 because we need the number
        # above the current one; also adding 2 because we need
        # the number AFTER the one above that current one.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i - 41 + 2:i - 39 + 2]) *
            int(all_values[i - 82 + 2:i - 80 + 2]) *
            int(all_values[i - 123 + 4:i - 121 + 4])
        )
    if current_product > largest_product:
        largest_product = current_product

    # DIAGONALLY - DOWNWARDS, LEFT.
    # 'i % 41': so that it applies to every column;
    # '>= 6': so that it only applies for numbers
    # which do have AT LEAST 3 adjoined numbers to their LEFT;
    # '- 41 * 3': smaller than the last three rows,
    # including the '\n' character of the fourth last row;
    # 'len(all_values) - 1': last index is 819 (i.e.
    # 'len(all_values) - 1'), and we subtract FROM the last index;
    # '<': the right part equals 695, and the index of that number
    # is the digit 6, but we don't need to go that far, because we
    # only need to go up to the beginning of the number, whose digit
    # is 3, and that will be enough for that last number to be taken into account.
    if i % 41 >= 6 and i < len(all_values) - 1 - 41 * 3:
        # Adding 41 to go to next number, right beneath the current one;
        # subtracting by 2 to go to the number BEFORE the one beneath.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i + 41 - 2:i + 41]) *
            int(all_values[i + 82 - 4:i + 82 - 2]) *
            int(all_values[i + 123 - 6:i + 123 - 4])
        )
    if current_product > largest_product:
        largest_product = current_product

    # DIAGONALLY - DOWNWARDS, RIGHT.
    # 'i % 41': so that it applies to every column;
    # '< 32': can't be the index of a number that hasn't
    # got AT LEAST three other numbers to its RIGHT;
    # '- 41 * 3': smaller than the last three rows,
    # including the '\n' character of the fourth last row;
    # 'len(all_values) - 1': last index is 819 (i.e.
    # 'len(all_values) - 1'), and we subtract FROM the last index;
    # '<': the right part equals 695, and the index of that number
    # is the digit 6, but we don't need to go that far, because we
    # only need to go up to the beginning of the number, whose digit
    # is 3, and that will be enough for that last number to be taken into account.
    if i % 41 < 32 and i < len(all_values) - 1 - 41 * 3:
        # Adding 41 to go to next number, right beneath the current one;
        # adding 2 to go to the number AFTER the one beneath.
        current_product = (
            int(all_values[i:i + 2]) *
            int(all_values[i + 41 + 2:i + 41 + 4]) *
            int(all_values[i + 82 + 4:i + 82 + 6]) *
            int(all_values[i + 123 + 6:i + 123 + 8])
        )
    if current_product > largest_product:
        largest_product = current_product


print("The greatest product is: ", largest_product, '.', sep='')

end_time = time.time()
print("This took", '{:0.9f}'.format(end_time - start_time), "seconds to execute.")


#
# Answer: 70.600.674.
#
