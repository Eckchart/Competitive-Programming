#include <iostream>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string dubstep_remix, original_song;
    cin >> dubstep_remix;

    for (short i = 0; i < dubstep_remix.size(); ++i)
    {
        if (dubstep_remix.substr(i, 3) == "WUB")
        {
            if (original_song != "" && original_song[original_song.size() - 1] != ' ')
            {
                original_song += " ";
            }
            // +2 and not +3 because we also increment 'i' every time in the 'for'.
            i += 2;
        }
        else
        {
            original_song += dubstep_remix[i];
        }
    }

    cout << original_song;
}