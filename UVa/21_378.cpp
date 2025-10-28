#include <iostream>
#include <iomanip>
using namespace std;
using pdd = pair<double, double>;


inline double get_slope(const pair<pdd, pdd> &line)
{
    return (line.first.second - line.second.second) / (line.first.first - line.second.first);
}


inline double get_free_term(const pair<pdd, pdd> &line)
{
    return (line.second.second * line.first.first - line.first.second * line.second.first)
            / (line.first.first - line.second.first);
}


int main()
{
    cout << "INTERSECTING LINES OUTPUT\n";
    
    cin.sync_with_stdio(0);
    
    int N;
    cin >> N;

    while (N--)
    {
        pdd p1, p2, p3, p4;
        cin >> p1.first >> p1.second >> p2.first >> p2.second >> p3.first >> p3.second >> p4.first >> p4.second;

        if (p1.first == p2.first && p3.first == p4.first)
        {
            // Or any combination of {p1, p2} and {p3, p4}.
            if (p1.first == p3.first)
            {
                cout << "LINE\n";
            }
            else
            {
                cout << "NONE\n";
            }
            continue;
        }
        else if (p1.first == p2.first)
        {
            cout << "POINT " << setprecision(2) << fixed << p1.first << " ";
            double slope2 = get_slope({p3, p4});
            double free_term2 = get_free_term({p3, p4});

            cout << slope2 * p1.first + free_term2 << "\n";
            continue;
        }
        else if (p3.first == p4.first)
        {
            cout << "POINT " << setprecision(2) << fixed << p3.first << " ";
            double slope1 = get_slope({p1, p2});
            double free_term1 = get_free_term({p1, p2});

            cout << slope1 * p3.first + free_term1 << "\n";
            continue;
        }

        // We are now guaranteed to not have lines parallel to the y-axis.
        double slope1 = get_slope({p1, p2}), slope2 = get_slope({p3, p4});
        double free_term1 = get_free_term({p1, p2}), free_term2 = get_free_term({p3, p4});
        if (slope1 == slope2)
        {
            if (free_term1 == free_term2)
            {
                cout << "LINE\n";
            }
            else
            {
                cout << "NONE\n";
            }
        }
        else
        {
            double res_x_coord = (free_term2 - free_term1) / (slope1 - slope2);
            double res_y_coord = slope1 * res_x_coord + free_term1;

            cout << "POINT ";
            cout << setprecision(2) << fixed << res_x_coord << " " << res_y_coord << "\n";
        }
    }
    
    cout << "END OF OUTPUT\n";
}
