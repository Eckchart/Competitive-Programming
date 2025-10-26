#include <iostream>
constexpr unsigned short value = 300, win = 0;
unsigned short lower_higher_win, lower_higher_lose;
unsigned long n;  // 1 <= n <= 200.000
char players[10];
char winning_player, losing_player;
long long stats[10][2];


int main()
{
    for (unsigned short i = 0; i < 5; ++i)
    {
        players[i] = 65 + i;
    }
    for (unsigned short i = 5; i < 10; ++i)
    {
        // 97 - 5 = 92.
        players[i] = 92 + i;
    }
    for (unsigned short i = 0; i < 10; ++i)
    {
        stats[i][0] = value;
    }
    for (unsigned short i = 0; i < 10; ++i)
    {
        stats[i][1] = win;
    }
    std::cin >> n;
    for (unsigned long i = 0; i < n; ++i)
    {
        std::cin >> winning_player >> losing_player;
        lower_higher_win = islower(winning_player) ? 97 : 65;
        lower_higher_lose = islower(losing_player) ? 97 : 65;
        stats[winning_player - lower_higher_win + (lower_higher_win == 97 ? 5 : 0)][1] += 
            stats[losing_player - lower_higher_lose + (lower_higher_lose == 97 ? 5 : 0)][0];
        if (stats[winning_player - lower_higher_win + (lower_higher_win == 97 ? 5 : 0)][0] + 50 <= 1000)
        {
            stats[winning_player - lower_higher_win + (lower_higher_win == 97 ? 5 : 0)][0] += 50;
        }
        if (stats[losing_player - lower_higher_lose + (lower_higher_lose == 97 ? 5 : 0)][0] - 50 >= 0)
        {
            stats[losing_player - lower_higher_lose + (lower_higher_lose == 97 ? 5 : 0)][0] -= 50;
        }
    }
    for (unsigned i = 0; i < 10; ++i)
    {
        std::cout << players[i] << " " << stats[i][1] << "\n";
    }
    return 0;
}

// Improve this.


// #ID: #2857.