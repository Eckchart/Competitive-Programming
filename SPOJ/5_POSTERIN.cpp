#include <iostream>
#include <stack>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int N, len, height;
    cin >> N >> len >> height;

    // In this case, 'lines' refer to the fact that if we put a poster somewhere,
    // then we've drawn a line having the poster's height (and the same length as the
    // poster), beginning at some building and ending at another; the line thus represents
    // that everything below it is covered by a poster as the one I've described.
    // Could have also named it 'heights', or something, I guess.
    stack<int> lines;
    lines.emplace(height);
    // Beginning with 1 because that corresponds basically with
    // the rectangle with the lowest height (and we'll not count
    // that one in our stack algorithm).
    int nr_posters = 1;

    for (int i = 1; i < N; ++i)
    {
        cin >> len >> height;

        if (height < lines.top())
        {
            while (!lines.empty() && height < lines.top())
            {
                lines.pop();
            }
            if (lines.empty() || height != lines.top())
            {
                ++nr_posters;
            }
        }
        else if (height > lines.top())
        {
            ++nr_posters;
        }
        // BTW, you don't have to push the height onto the stack if it's equal
        // to the top height, but it doesn't cost us much if we do that, plus
        // it'll be pretty ugly if I (write code to) exclude that.
        lines.emplace(height);
    }

    cout << nr_posters;
}


// Note: as you can see, the length of each building doesn't matter in the final algorithm,
// but I guess it makes more "realistic" sense to include each building's length, I reckon.
