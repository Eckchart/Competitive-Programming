#include <fstream>
using namespace std;
/* 1 <= t <= 100;
 * j = 1 || j = 2;
 * full information about all of
 * these variables here (is) present
 * on the problem's respective page.
 */
unsigned short int z1, l1, h1, m1, z2, l2, h2, m2, t, j;

int main()
{
    unsigned short int z3, h3, m3;  // "Output" variables for j = 1 (we needn't know the month);
    ifstream fisierIN("parcare.in");
    fisierIN >> z1 >> l1 >> h1 >> m1 >> z2 >> l2 >> h2 >> m2 >> t >> j;
    fisierIN.close();
    ofstream fisierOUT("parcare.out");
    z3 = z2 - z1;  // Setting it to this by default (as we need it to be so).

    // DAYS:
    if ((l1 == 1 || l1 == 3 || l1 == 5 || l1 == 7 || l1 == 8 || l1 == 10 || l1 == 12) && ((h2 > h1)
    || (h2 == h1 && m2 >= m1)) && (z2 != z1))
    {
        if (l2 > l1) z3 = 31 - z1 + z2;
        else (z3 = z2 - z1);
    }
    if ((l1 == 1 || l1 == 3 || l1 == 5 || l1 == 7 || l1 == 8 || l1 == 10 || l1 == 12) && ((h2 < h1)
    || (h2 == h1 && m2 < m1)) && (z2 != z1))
    {
        if (l2 > l1) z3 = 31 - z1 + z2 - 1;
        else (z3 = z2 - z1 - 1);
    }
    if ((l1 == 4 || l1 == 6 || l1 == 9 || l1 == 11) && ((h2 > h1) || (h2 == h1 && m2 >= m1)) && (z2 != z1))
    {
        if (l2 > l1) z3 = 30 - z1 + z2;
        else (z3 = z2 - z1);
    }
    if ((l1 == 4 || l1 == 6 || l1 == 9 || l1 == 11) && ((h2 < h1) || (h2 == h1 && m2 < m1)) && (z2 != z1))
    {
        if (l2 > l1) z3 = 30 - z1 + z2 - 1;
        else (z3 = z2 - z1 - 1);
    }
    if ((l1 == 2) && ((h2 > h1) || (h2 == h1 && m2 >= m1)) && (z2 != z1))
    {
        if (l2 > l1) z3 = 28 - z1 + z2;
        else (z3 = z2 - z1);
    }
    if ((l1 == 2) && ((h2 < h1) || (h2 == h1 && m2 < m1)) && (z2 != z1))
    {
        if (l2 > l1) z3 = 28 - z1 + z2 - 1;
        else (z3 = z2 - z1 - 1);
    }

    // HOURS:
    if (h2 > h1 && m2 >= m1) h3 = h2 - h1;
    if (h2 > h1 && m2 < m1) h3 = h2 - h1 - 1;
    if (h2 <= h1 && m2 < m1) h3 = 23 - h1 + h2;
    if (h2 <= h1 && m2 >= m1) h3 = 24 - h1 + h2;
    if (h3 == 24) h3 = 0;

    // MINUTES:
    m3 = 60 - m1 + m2;
    if (m3 >= 60) m3 %= 60;

    unsigned short int m4 = z3*1440 + h3*60 + m3;  // The TOTAL difference (between entry and departure), in MINUTES.
    if (j == 1) fisierOUT << m4;
    if (j == 2)
    {
        unsigned short int h4 = m4/60;  // (NOT THE TOTAL) Difference between entry and departure in hours.

		/* If the (total) parking time IS divisible by 60, we multiply
         * the tax per hour by the parking time (in hours).
         */
        if (m3 == 0 && h4 > 0) fisierOUT << t*h4;

        /* If the (total) parking time is strictly smaller
         * than 16 minutes, the tax is not perceived
         * (because that's what the problem says).
         */
        if (m3 <= 15 && h4 == 0) fisierOUT << 0;

        /* If the (total) parking time is higher than 15 minutes
         * and it is NOT divisible by 60 (since the parking time is
         * counted in MINUTES (60 minutes = 1 hour)), we multiply it by
         * the tax per hour PLUS ONE ADDITIONAL HOUR, because,
         * for instance, even if you left your car there for
         * 4 hours AND 30 MINUTES, that IS more than 4 hours
         * and so those 30 minutes COUNT as an ADDITIONAL HOUR.
         */
        if (m3 > 15 && (h4 > 0 || h4 == 0)) fisierOUT << t*(h4 + 1);
    }
    fisierOUT.close();
    return 0;
}


// ID: #1470.