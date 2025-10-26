#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short n;
    cin >> n;

    char encoded[2000];
    cin >> encoded;

    char decoded[2000];
    decoded[n] = '\0';

    short dec_index = (n - 1) / 2, enc_index = 0;
    switch (n % 2)
    {
    case 0:
        decoded[dec_index] = encoded[enc_index++];

        for (short i = 1; i < n / 2; ++i)
        {
            decoded[dec_index + i] = encoded[enc_index++];
            decoded[dec_index - i] = encoded[enc_index++];
        }
        decoded[dec_index + n / 2] = encoded[enc_index];

        break;

    default:
        decoded[dec_index] = encoded[enc_index++];

        for (short i = 1; i <= n / 2; ++i)
        {
            decoded[dec_index - i] = encoded[enc_index++];
            decoded[dec_index + i] = encoded[enc_index++];
        }
    }

    cout << decoded;
}