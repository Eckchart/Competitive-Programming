#include <fstream>
#include <vector>
using namespace std;


int LCM(int a, int b)
{
    auto gcd = [](int _a, int _b)
    {
        while (_b)
        {
            int aux = _b;
            _b = _a % _b;
            _a = aux;
        }
        return _a;
    };

    // If we wouldn't do this, we'd have to do
    // 'return (a * b) / gcd(a, b)' (the usual formula).
    // The problem with this, though, is that since both 'a' and 'b' are actually
    // separate 'd's (as they are called in the problem), they can be as large as
    // 10^9 (as stated in the problem); by multiplying the two, in most cases we will
    // get overflow, since the int data type only supports integers a bit larger than
    // 2 * 10^9, and by doing e.g. 10^9 * 10^9 (max. value) you get 10^18!
    // Another, probably way simpler solution would be to just manually cast one of
    // the factors ('a' or 'b') to a long long or higher (i.e. to do ((LL)a * b), or
    // vice-versa), in that case the other number will be "promoted" to a long long,
    // or whatever type you chose, automatically, so we only need to do it for one number.
    // But since the gcd of two numbers divides *both* numbers, we can just do 'a / gcd(a, b) * b'
    // or 'b / gcd(a, b) * a' and avoid all that overflow/casting!
    return a / gcd(a, b) * b;
}


int main()
{
    ifstream fin("cmmdc0.in");
    
    short N;
    fin >> N;
    vector<int> nrs;

    for (short i = 0; i < N; ++i)
    {
        int nr;
        fin >> nr >> nr;

        nrs.emplace_back(nr);
    }

    int res = 1;
    for (const int &nr : nrs)
    {
        res = LCM(res, nr);
    }

    ofstream fout("cmmdc0.out");
    fout << res;
}


// ID: #1967.