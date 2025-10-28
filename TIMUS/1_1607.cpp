#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short petr_initial_fare, petr_raise, taxi_initial_fare, taxi_decrease;
    cin >> petr_initial_fare >> petr_raise >> taxi_initial_fare >> taxi_decrease;

    if (petr_initial_fare > taxi_initial_fare)
    {
        cout << petr_initial_fare;
        return 0;
    }
    if (petr_initial_fare + petr_raise > taxi_initial_fare)
    {
        cout << taxi_initial_fare;
        return 0;
    }
    while (true)
    {
        petr_initial_fare += petr_raise;
        if (taxi_initial_fare - taxi_decrease < petr_initial_fare)
        {
            cout << petr_initial_fare;
            return 0;
        }

        taxi_initial_fare -= taxi_decrease;
        if (petr_initial_fare + petr_raise > taxi_initial_fare)
        {
            cout << taxi_initial_fare;
            return 0;
        }
    }
}