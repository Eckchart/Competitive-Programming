# A(0, 0) = 1;
# A(1, 1) = 3;
# A(2, 2) = 7;
# A(3, 3) = 61;
# A(4, 4) = 2 ** (2 ** (2 ** 65536)) - 3;
# A(5, 5) = very big;
# A(6, 6) = very very big.

# => A(4, n) = 2**(2**...(2**65536)) - 3, n - 1 times ('2' appears
# n - 1 times, as an aid, also: A(4, 0) = 13 AND A(4, 1) = 65533);
# => A(3, n) = 2**(n + 3) - 3;
# => A(2, n) = 2*n + 3;
# => A(1, n) = n + 2;
# => A(0, n) := n + 1;

# I basically calculated A(n, n), n >= 4 with some generalisations;
# after that it DID take some tens of hours to realise
# 2**(2**(...**(65536))) [n - 1 times] % 14**8 = 829.575.168
# for any positive integer n >= 7, after having ended up on
# (quite) a few dead ends. The above equality can be re-written as:
# A(4, n) % 14**8 = 829.575.165,
# or:
# (A(4, n) + 3) % 14**8 = 829.575.168,
# BOTH of those for any positive integer n >= 7.
# (By the way, for n >= 4 and q >= 2, A(n, q) is always of the form
# 2**(2**(...**(65536))) - 3, 'a' times, 'a' being some positive integer;
# A(0, 0) + A(1, 1) + A(2, 2) + A(3, 3) yields 72; since we have
# three numbers of the form '2**(2**(...**(65536))) - 3', we will
# get 72 - 3 * 3 + 'three numbers of the form 2**(2**(...**(65536)))',
# which is 63 + 'three numbers of the form 2**(2**(...**(65536)))', too.)


#
# Answer: 1.098.988.351.
#
