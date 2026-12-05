/* sine and arcsine, without a library.
   A rewrite of a program I wrote in 2023 and lost. The algorithm is the
   original one; this code was written again from scratch. The arcsine step
   is arranged to avoid the cancellation the straightforward form has. */

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

/* sin(x), by halving and doubling.
   Shrink the angle until it is so small that sin(y) is just y, then walk it
   back up with the double-angle identity  sin(2a) = 2 sin(a) cos(a), and
   cos(a) = sqrt(1 - sin(a)^2), the same number of times. */
double mySin(double x)
{
    const int N = 20;
    double y = x;
    for (int i = 0; i < N; ++i) y /= 2.0;            // shrink
    double s = y;                                     // sin(y) ~ y
    for (int i = 0; i < N; ++i) s = 2.0 * s * sqrt(1.0 - s * s);   // double back
    return s;
}

/* asin(v): the same identity run backwards.
   From  v = sin(2a) = 2 s sqrt(1 - s^2),  solving for s gives
       s = sqrt( (1 - sqrt(1 - v*v)) / 2 )
   applied N times, then multiplied back up by 2^N.
   Written here as  v / sqrt(2 (1 + sqrt(1 - v*v))), which is the same
   number without subtracting two nearly equal values. */
double myAsin(double v)
{
    const int N = 20;
    double sign = (v < 0.0) ? -1.0 : 1.0;
    double s = fabs(v);
    for (int i = 0; i < N; ++i) s = s / sqrt(2.0 * (1.0 + sqrt(1.0 - s * s)));
    return sign * s * 1048576.0;                      // 2^20
}

int main()
{
    cout << setprecision(17);

    cout << "sin\n";
    double xs[] = {0.0, 0.1, 0.5, 1.0, 1.5707963267948966, 2.0, 3.0,
                   3.1415926535897931, -1.0, -2.5};
    for (double x : xs)
        cout << "  x=" << setw(20) << x
             << "  mine=" << setw(20) << mySin(x)
             << "  lib="  << setw(20) << sin(x)
             << "  err="  << fabs(mySin(x) - sin(x)) << "\n";

    cout << "\nasin\n";
    double vs[] = {0.0, 0.1, 0.5, 0.7071067811865476, 0.9, 0.99, -0.5};
    for (double v : vs)
        cout << "  sin=" << setw(20) << v
             << "  mine=" << setw(20) << myAsin(v)
             << "  lib="  << setw(20) << asin(v)
             << "  err="  << fabs(myAsin(v) - asin(v)) << "\n";

    return 0;
}
