#include <iostream>
#include <bitset>
#include <vector>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
const int MAX_N = 1e7;
vector<int> primes = {2};
vector<int> index_of(MAX_N);
bitset<MAX_N + 1> is_prime;
int nr_primes;


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= MAX_N; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_N; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_N; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    index_of[2] = 0;
    for (int i = 3; i <= MAX_N; i += 2)
    {
        if (is_prime[i] == 0)
        {
            primes.emplace_back(i);
            index_of[i] = ++nr_primes;
        }
    }
}


int b_search(const int &nr)
{
    int left = 0, right = nr_primes, mid;
    int res_prime;
    while (left <= right)
    {
        mid = left + (right - left) / 2;

        if (primes[mid] < nr)
        {
            res_prime = primes[mid];
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return res_prime;
}


int main()
{
    eratosthenes();
    
    cin.sync_with_stdio(0);

    int N;
    while (cin >> N)
    {
        if (N < 8)
        {
            cout << "Impossible.\n";
            continue;
        }
        
        vector<int> goldbach_rep;

        // If N is odd, we can write it as 2 + 3 + even_number, and since the fact that
        // an even number can be written as the sum of two primes has *DEFINITELY* been
        // verified until 2^64 - 1, and is most likely true in general, we will just have
        // to decompose the remaining even number into two primes, which is quite easy and
        // doesn't require too many lines of code or too much thinking or anything.
        if (N % 2)
        {
            goldbach_rep.push_back(2);
            goldbach_rep.push_back(3);
            N -= 5;
        }
        // If N is even, we can write it as 2 + 2 + even_number, and then do the same thing
        // as what we discussed above.
        else
        {
            // This line simply adds two 2s at the beginning of the vector (well, the vector
            // is empty when we insert the 2s, so it doesn't really matter where we insert them
            // but that we just insert two 2s).
            goldbach_rep.insert(begin(goldbach_rep), 2, 2);
            N -= 4;
        }

        // Get highest prime <= N (N is even at this point, so the equal sign in
        // '<=' doesn't really matter).
        int cur_prime = b_search(N);
        while (is_prime[N - cur_prime] == 1)
        {
            cur_prime = primes[index_of[cur_prime] - 1];
        }
        goldbach_rep.push_back(N - cur_prime);
        goldbach_rep.push_back(cur_prime);

        for (int i = 0; i < 3; ++i)
        {
            cout << goldbach_rep[i] << " ";
        }

        // 1000% you have to do it like this.
        cout << goldbach_rep[3] << "\n";
    }
}
