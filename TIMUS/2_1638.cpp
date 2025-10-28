#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int thiccness_vol, thiccness_bc, start_vol, end_vol;
    cin >> thiccness_vol >> thiccness_bc >> start_vol >> end_vol;

    if (start_vol < end_vol)
    {
        cout << 2 * thiccness_bc * (end_vol - start_vol) + thiccness_vol * (end_vol - start_vol - 1);
        return 0;
    }
    if (start_vol == end_vol)
    {
        cout << thiccness_vol;
        return 0;
    }
    
    // start_vol > end_vol
    cout << (start_vol - end_vol + 1) * thiccness_vol + 2 * thiccness_bc * (start_vol - end_vol);
}
