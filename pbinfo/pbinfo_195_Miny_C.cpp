#include <fstream>
#include <vector>
using namespace std;
const int SQRT_MAX_NR = 1e4;
vector<int> prime_facs_map(SQRT_MAX_NR);


int gcd(int a, int b)
{
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


void get_prime_facs(int &nr)
{
    while (nr % 2 == 0)
    {
        nr /= 2;
        ++prime_facs_map[2];
    }

    for (int fac = 3; fac * fac <= nr; fac += 2)
    {
        while (nr % fac == 0)
        {
            ++prime_facs_map[fac];
            nr /= fac;
        }
    }

    if (nr > 1)
    {
        ++prime_facs_map[nr];
    }
}


int main()
{
    ifstream fin("miny.in");
    
    int N;
    fin >> N;
    
    int tens_digit = 1;
    while (N--)
    {
        int nr;
        fin >> nr;

        // You *do* get problems if you do something like '((tens_digit * nr) % 100) / 10',
        // see sample test #2, for example (basically I think the problem arises if the product
        // 'tens_digit * nr' is < 10).
        tens_digit = (tens_digit * nr) % 100;
        get_prime_facs(nr);
    }

    vector<pair<int, int>> prime_facs_list;
    if (prime_facs_map[2] != 0)
    {
        prime_facs_list.push_back({2, prime_facs_map[2]});
    }
    // Get gcd of the (number of) occurrences of the prime factors
    // (i.e. of the exponents of the prime factors):
    int gcd_exps = prime_facs_map[2], nr_diff_prime_facs = !!prime_facs_map[2];
    for (int nr = 3; nr <= SQRT_MAX_NR; nr += 2)
    {
        if (prime_facs_map[nr] != 0)
        {
            gcd_exps = gcd(gcd_exps, prime_facs_map[nr]);
            ++nr_diff_prime_facs;
            prime_facs_list.push_back({nr, prime_facs_map[nr]});
        }
    }

    ofstream fout("miny.out");

    fout << tens_digit / 10 << "\n" << nr_diff_prime_facs << "\n";
    for (const auto &prime_fac : prime_facs_list)
    {
        fout << prime_fac.first << " " << prime_fac.second / gcd_exps << "\n";
    }
}


// ID: #955.