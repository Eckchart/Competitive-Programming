// Computational Geometry Theory/Algorithms
#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const double pi = acos(-1);


// RADIAN TO SEXAGESIMAL:

// 1 radian = 180 / pi sexagesimal degrees;
// 1 degree = pi / 180 radians.


// =============================================================================
// ================== POLAR COORDINATES / COMPLEX ANALYSIS =====================
// =============================================================================


/*

Let z be a complex number of the form a + bi.

Trigonometrically, we can also write z as:
z = (r * cos(theta) + i * r * sin(theta)) = r * (cos(theta) + i * sin(theta)), where:
- r = the distance from the origin to the point (a + bi) (in polar coordinates),
  corresponding more simply to the coordinates (a, b);
  r = sqrt(a^2 + b^2), via Pythagoras' Theorem;
- theta is called the *ARGUMENT* and is the angle the line forms with the x-axis.
  theta = arctan(b / a), via simple trigonometry;
- a = r * cos(theta), b = r * sin(theta), via simple trigonometry.

*/


// ========================== EULER'S FORMULA ==================================

/*

Recall that any complex number z can be written as:
z = r * (cos(theta) + i * sin(theta)) = x + i * y = r * e^(i * theta) [e is Euler's Constant].
(Probably useful to see wikipedia to understand the 3rd equality, e.g.: https://en.wikipedia.org/wiki/Euler%27s_formula
(i.e., it's true because of Euler's Formula, which says that e^(i * x) = cos(x) + i * sin(x), and since we
know that z = r * (cos(theta) + i * sin(theta)), and if we substitute 'theta' for 'x' in Euler's Formula,
we get 'e^(i * theta) = cos(theta) + i * sin(theta)', which is equal to the second factor in this
representation of 'z', i.e. it results that z = r * e^(i * theta)).)

Anyway, this leads to:
e^z = e^(x + i * y) = e^x * e^(i * y) = e^x * (cos(y) + i * sin(y)),

which further leads to:
cos(theta) = Re(e^(i * theta)) = (e^(i * theta) + e^-(i * theta)) / 2,
sin(theta) = Im(e^(i * theta)) = (e^(i * theta) - e^-(i * theta)) / (2 * i).

*/


// =========================== USEFUL FUNCTIONS ================================


using CD = complex<double>;
using CCD_AMP = const CD&;
const double EPSILON = 1E-15;


// The angle the complex number 'a' makes with the x-axis.
inline double theta(CCD_AMP a)
{
    return atan2(a.imag(), a.real());
}


inline double length(CCD_AMP a)
{
    // This returns basically sqrt(a^2 + b^2), i.e. the magnitude/norm of the complex number a;
    // *DO NOT USE THIS IF YOU DON'T NEED THE SQUARE ROOT APPLIED TO THE RESULT*; hypot is a slow
    // function, so if you don't need the square root and the squared distance is enough, use *DOT PRODUCT*.
    return hypot(a.imag(), a.real());
}


// The result will be a vector of magnitude one (a unit vector),
// having the same direction as 'a'...
inline CD normalise(CCD_AMP a)
{
    return a / length(a);
}


// Dot product of two complex numbers.
inline double DOT_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).real();
}


// Cross product of two complex numbers;
// if a = x1 + y1 * i, b = x2 + y2 * i, then this
// computes 'x1 * y2 - x2 * y1'.
// BTW, if we have a = (x1, y1), b = (x2, y2) (i.e. 2d points), the cross product
// between them will give the following *SCALAR*: x1 * y2 - x2 * y1.
inline double CROSS_PRODUCT(CCD_AMP a, CCD_AMP b)
{
    return (conj(a) * b).imag();
}


// USE *THIS* IF THE SQUARE OF THE LENGTH SUFFICES AND YOU DON'T
// ACTUALLY NEED ITS EXACT VALUE.
inline double SQUARED_LENGTH(CCD_AMP a)
{
    return DOT_PRODUCT(a, a);
}


// Creates a vector out of complex numbers 'a' and 'b', which has the direction a -> b.
// The reasoning behind this, I reckon, is that in 'i' and 'j' coordinates a
// vector A->B is equal to:
// '(xB - xA) * i + (yB - yA) * j'; removing the unit vectors, for it is obvious
// the 'x' part gets multiplied by 'i' and the 'y' part by 'j', we simply get
// (xB - xA) + (yB - yA), for a = xA + yA * i, b = xB + yB * i ('i' obviously being
// the imaginary unit here); since the difference between two complex numbers is
// defined as it is, we get that b - a = (xB - xA) + i * (yB - yA), which is just
// like if we made a vector from two points in the normal Cartesian Coordinate System
// (i.e., not in polar coordinates, where the coordinates are complex), in this case
// it's just that the numbers are complex, but we know that we still can "place" them
// in a coordinate system, by just taking their real part to be the resulting point's
// value on the x-axis and their imaginary part to be the resulting point's value on
// the y-axis (thus making it possible to create a vector from the points represented
// by the complex numbers, like here, etc.).
inline CD CREATE_VECTOR(CCD_AMP a, CCD_AMP b)
{
    return b - a;
}


inline bool are_equal(CCD_AMP a, CCD_AMP b)
{
    // If a = x1 + y1 * i and b = x2 + y2 * i, then the whole thing (before the '<'),
    // will be equal to 'x2 * (x2 - x1) + y2 * (y2 - y1)' which I guess would equal
    // 0 for two equal complex numbers, of course in our case we're comparing that with
    // some EPSILON suitable for the given problem.
    return DOT_PRODUCT(CREATE_VECTOR(a, b), CREATE_VECTOR(a, b)) < EPSILON;
}


// Let alpha be P's current angle, and let beta be the angle by which we want to
// rotate P; in our function (this function) P is 'Z' and beta is 'angle'.
// We have P = r * exp(alpha * i), and we want to obtain P' = r * exp((alpha + beta) * i);
// We can manipulate P' as follows: P' = r * exp(alpha * i) * exp(beta * i) = P * exp(beta * i);
// To calculate exp(beta * i), we can just make a complex number on the fly with imaginary part equal
// to beta (and real part equal to 0), and have that raised to the power of 'e'.
inline CD ROTATE_AROUND_ORIGIN(CCD_AMP Z, const double angle)
{
    return Z * exp(complex<double>(0, angle));
}


// ROTATE POINT Z ABOUT A POINT 'Q'.
// STEPS:
// 1) Simply rotate point Z about the origin, as done previously.
// 2) Add to that point Q in order to shift it to the correct place.
inline CD ROTATE_AROUND_POINT(CCD_AMP Z, CCD_AMP Q, const double angle)
{
    return ROTATE_AROUND_ORIGIN(CREATE_VECTOR(Q, Z), angle) + Q;
}


// REFLECT (MIRROR) VECTOR V AROUND POINT M TO OBTAIN V', WHEREIN ALL POINTS
// "STEM" FROM THE ORIGIN.
inline CD REFLECT_AROUND_POINT_FROM_ORIGIN(CCD_AMP V, CCD_AMP M)
{
    return conj(V / M) * M;
}


// Reflect point p1 around p0-p1'.
inline CD REFLECT_AROUND_POINT(CCD_AMP p, CCD_AMP p0, CCD_AMP p1) 
{
    CCD_AMP z = p - p0, w = p1 - p0;
    return conj(z / w) * w + p0;
}


// Or:
inline CD REFLECT_AROUND_POINT2(CCD_AMP A, CCD_AMP B, CCD_AMP C) 
{
    CCD_AMP v1 = CREATE_VECTOR(A, C), v2 = CREATE_VECTOR(A, B);
    return conj(v1 / v2) * v2 + A;
}


// =============================================================================
// ============================== LINE EQUATIONS ===============================
// =============================================================================


/*

Given P0 = (x0, y0) and P1 = (x1, y1), then
(y0 - y1)x + (x1 - x0)y + (x0 * y1 - x1 * y0) = 0;
this can be easily converted to y = mx + b as well, also
by remembering that m = (y0 - y1) / (x0 - x1).

*/

/*

If line L makes an angle 'theta' with the x-axis then we can also express
the equation of that line as:

-sin(theta) * x + cos(theta) * y + (sin(theta) * x0 - cos(theta) * y0) = 0

And, using Parametric equation:
P(t) = (x0 + t * cos(theta), y0 + t * sin(theta))

*/


// =========================== USEFUL FUNCTIONS ================================


// Compares two *real* numbers a and b;
// returns -1 if a < b;
// returns 0 if a = b (in our function, if a - b <= EPSILON,
// where EPSILON is a sufficiently low value which dictates the
// amount of precision we want in our real numbers);
// returns 1 if a > b.
inline int real_compare(const double a, const double b)
{
    if (fabs(a - b) <= EPSILON)
    {
        return 0;
    }
    return a < b ? -1 : 1;
}


// Check if point C lies on line AB.
inline bool is_collinear(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    // If cross product between the vectors A->B and A->C is 0 (or, in our case, less
    // than some chosen EPSILON), then the three points *ARE* collinear.
    // I guess most of the time it'll be easier to check the slopes of the lines AB and AC...
    return fabs(CROSS_PRODUCT(CREATE_VECTOR(A, B), CREATE_VECTOR(A, C))) < EPSILON;
}


// Here, we check not only if point C lies on the line (A, B), but if it lies
// on the *ray* A -> B (i.e. having direction A -> B); not sure what difference that
// would be over ray B -> A (having direction B -> A), but anyway;
// if 'angle' is acute, then it lies in A -> B direction, otherwise
// B -> A direction; the angle between A -> C and B -> C is acute iff the dot product
// between the two is > 0
inline bool is_on_ray(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    if (!is_collinear(A, B, C))
    {
        return false;
    }
    return real_compare(DOT_PRODUCT(CREATE_VECTOR(A, B), CREATE_VECTOR(A, C)), 0) == 1;
}

// Second way of doing it: normalising vector A->B and vector A->C
// (e.g. if you normalise (0, 10) you get (0, 1)).
// If the two normalised vectors are the same, then point C *is*
// on the ray A->B.
inline bool is_on_ray2(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    if (length(C - A) < EPSILON)
    {
        // The three points have the same (x, y) coordinate.
        return true;
    }
    return are_equal(normalise(CREATE_VECTOR(A, B)), normalise(CREATE_VECTOR(A, C)));
}


// Point C is on segment AB if it is on the rays A->B and B->A (thus, we
// can write this function as follows:).
inline bool is_on_segment(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    // Or you could have used the other function.
    return is_on_ray2(A, B, C) && is_on_ray2(B, A, C);
}


// You can also do it like this:
// If distance from A to B is equal to the distance from A to C plus (+) the distance
// from C to B, then point C does lie on the segment AB.
inline bool is_on_segment2(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    double len_AB = length(CREATE_VECTOR(A, B)), len_AC = length(CREATE_VECTOR(A, C)),
           len_CB = length(CREATE_VECTOR(C, B));
    
    return real_compare(len_AB - (len_AC + len_CB), 0) == 0;
}


// Distance from point C to line A-B:
// From Wikipedia: the cross product can be (geometrically) interpreted as the (total)
// positive area of the parallelogram having a and b as sides;
// From the formula 'area = 1/2 * base * height' for a triangle, we have
// height = (2 * area) / base; We take the base to be AB, and the '2 * area' to
// be the cross product between the vectors A->B and A->C, which simply follows from the
// geometric definition of the cross product stated on Wikipedia (in this case, we treat
// AC and AB as the sides 'a' and 'b' (or vice-versa, doesn't matter)).
inline double dist_to_line(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    // Could also do like at school: (abs(a * x0 + b * y0 + c)) / sqrt(a^2 + b^2).
    return fabs(CROSS_PRODUCT(CREATE_VECTOR(A, B), CREATE_VECTOR(A, C))) / length(CREATE_VECTOR(A, B));
}


// Distance from point C to segment A-B.
inline double dist_to_segment(CCD_AMP A, CCD_AMP B, CCD_AMP C)
{
    CCD_AMP AB = CREATE_VECTOR(A, B), AC = CREATE_VECTOR(A, C),
            BC = CREATE_VECTOR(B, C);
    double d1 = DOT_PRODUCT(AB, AC), d2 = DOT_PRODUCT(AB, AB);

    if (d1 <= 0)
    {
        // The point itself would be:
        const CD point = A;
        return length(AC);
    }
    if (d2 <= d1)
    {
        // The point itself would be:
        const CD point = B;
        return length(BC);
    }

    double t = d1 / d2;
    const CD point = A + t * AB;
    return length(C - (A + AB * t));
}


// Distance from point C to segment A-B, via rotating segment A-B so that
// it is on the x-axis...
inline void dist_to_segment_origin(CD A, CD B, CD C)
{
    B -= A, C -= A;

    double ang = theta(B);
    B = ROTATE_AROUND_ORIGIN(B, -ang);  // A-B is now on the x axis.
    C = ROTATE_AROUND_ORIGIN(C, -ang);

    // I guess point A is at the origin now (i.e. it has coords (0, 0))...
    if (C.real() <= 0)
    {
        cout << length(C) << " left of segment (AB).";
    }
    else if (C.real() >= B.real())
    {
        cout << length(CREATE_VECTOR(B, C)) << " right of segment (AB).";
    }
    else
    {
        cout << fabs(C.imag()) << " above segment (AB).";
    }
}


// =============================================================================
// ============================ LINE INTERSECTION ==============================
// =============================================================================


bool set_segs_intersect(CCD_AMP a, CCD_AMP b, CCD_AMP c, CCD_AMP d, CD &intersect)
{
    double d1 = CROSS_PRODUCT(CREATE_VECTOR(b, a), CREATE_VECTOR(c, d)), d2 = CROSS_PRODUCT(CREATE_VECTOR(c, a), CREATE_VECTOR(c, d));
    double d3 = CROSS_PRODUCT(CREATE_VECTOR(b, a), CREATE_VECTOR(c, a));

    if (fabs(d1) < EPSILON)
    {
        return false;  // Parallel or Identical.
    }

    double t1 = d2 / d1, t2 = d3 / d1;
    intersect = a + (b - a) * t1;

    if (t1 < -EPSILON || t2 < -EPSILON || t2 > 1 + EPSILON)
    {
        return false;  // e.g. ab is ray, cd is segment, etc...
    }
    return true;
}


// Counter-Clockwise Test.
/** Returns: +1 if the angle formed by points 'p2' and 'p1' is >= 0;
 *           -1 if the angle formed by points 'p2' and 'p0' is <= 0;
 *            0 if 'p2' lies somewhere on the segment [p0, p1] (thus, including p0 and p1).
 */
int CCW(CCD_AMP p0, CCD_AMP p1, CCD_AMP p2)
{
    CD v1(CREATE_VECTOR(p0, p1)), v2(CREATE_VECTOR(p0, p2));
    if (CROSS_PRODUCT(v1, v2) > +EPSILON)
    {
        return +1;
    }
    if (CROSS_PRODUCT(v1, v2) < -EPSILON)
    {
        return -1;
    }
    if (v1.real() * v2.real() < -EPSILON || v1.imag() * v2.imag() < -EPSILON)
    {
        return -1;
    }
    if (norm(v1) < norm(v2) - EPSILON)
    {
        return +1;
    }

    return 0;
}


bool seg_seg_intersect(CCD_AMP p1, CCD_AMP p2, CCD_AMP p3, CCD_AMP p4)
{
    // Case handling in case a segment is in fact just a point.
    bool x = p1 == p2, y = p3 == p4;
    if (x && y)
    {
        return p1 == p3;
    }
    if (x)
    {
        return CCW(p3, p4, p1) == 0;
    }
    if (y)
    {
        return CCW(p1, p2, p3) == 0;
    }

    return CCW(p1, p2, p3) * CCW(p1, p2, p4) <= 0 && CCW(p3, p4, p1) * CCW(p3, p4, p2) <= 0;
}


// =============================================================================
// ================================= CIRCLES ===================================
// =============================================================================


vector<CD> line_circle_intersect(CCD_AMP p0, CCD_AMP p1, CCD_AMP circle_center, const double radius)
{
    const double a = DOT_PRODUCT(p1 - p0, p1 - p0);
    const double b = 2.0 * DOT_PRODUCT(p1 - p0, p0 - circle_center);
    const double c = DOT_PRODUCT(p0 - circle_center, p0 - circle_center) - radius * radius;
    double f = b * b - 4 * a * c;

    vector<CD> res;
    if (real_compare(f, 0) >= 0)
    {
        if (real_compare(f, 0) == 0)
        {
            f = 0;
        }
        double t1 = (-b + sqrt(f)) / (2 * a);
        double t2 = (-b - sqrt(f)) / (2 * a);
        res.emplace_back(p0 + t1 * (p1 - p0));
        if (real_compare(f, 0) != 0)
        {
            res.emplace_back(p0 + t2 * (p1 - p0));
        }
    }

    return res;
}


vector<CD> circle_circle_intersect(CCD_AMP center1, const double radius1, CCD_AMP center2, const double radius2)
{
    auto make_safe_acos = [](const double t) -> double
    {
        if (t > 1)
        {
            return 1;
        }
        if (t < -1)
        {
            return -1;
        }
        return t;
    };
    auto get_angle = [&](const double a, const double b, const double c) -> double
    {
        double t = b * b + c * c - a * a;
        t /= 2 * b * c;
        return acos(make_safe_acos(t));
    };


    // Same centers *and* same radii (and the circles *aren't* points (the radii are > 0)).
    if (are_equal(center1, center2) && real_compare(radius1, radius2) == 0 && real_compare(radius1, 0) > 0)
    {
        return vector<CD>(3, center1);  // Infinity of intersecting points.
    }

    double ang1 = theta(center2 - center1), ang2 = get_angle(radius2, length(center2 - center1), radius1);
    if (isnan(ang2))  // if radius == 0 or distance (length(center2 - center1)) == 0.
    {
        ang2 = 0;  // Fix.
    }

    vector<CD> res{polar(radius1, ang1 + ang2) + center1};
    if (real_compare(DOT_PRODUCT(res[0] - center1, res[0] - center1), radius1 * radius1) != 0
        || real_compare(DOT_PRODUCT(res[0] - center2, res[0] - center2), radius2 * radius2) != 0)
    {
        return vector<CD>();
    }

    res.emplace_back(polar(radius1, ang1 - ang2) + center1);
    if (are_equal(res[0], res[1]))  // If the points are the same, we have only 1 intersection.
    {
        res.pop_back();
    }

    return res;
}


// Returns the radius and its coordinates of a circle tangent to 3 given points,
// such a circle being unique.
pair<double, CD> find_circle(CCD_AMP a, CCD_AMP b, CCD_AMP c)
{
    CD median1 = (a + b) / 2.0, vec1 = CREATE_VECTOR(a, b), perp_vec1(vec1.imag(), -vec1.real());
    CD median2 = (b + c) / 2.0, vec2 = CREATE_VECTOR(c, b), perp_vec2(vec2.imag(), -vec2.real());
    CD end1 = median1 + perp_vec1, end2 = median2 + perp_vec2, center;
    set_segs_intersect(median1, end1, median2, end2, center);

    return {length(a - center), center};
}


// Welzl's randomised algorithm for finding the Minimal Enclosing Circle of a set P of N points (in O(N) time).

CD center;
double radius;
// The algorithm per se.
void Welzl(vector<CD> &points, vector<CD> &R, int &n)
{
    if (n == 0 && R.size() == 2)
    {
        center = (R[0] + R[1]) / 2.0;
        radius = length(R[0] - center);
    }
    else if (R.size() == 3)
    {
        // Or 'make_pair(radius, center) = find_circle(R[0], R[1], R[2])'.
        tie(radius, center) = find_circle(R[0], R[1], R[2]);
    }
    else if (n == 0)
    {
        center = radius = 0;
        if (!R.empty())  // Not sure if this is needed (probably not).
        {
            center = R[0];
        }
    }
    else
    {
        --n;
        Welzl(points, R, n);
        if (length(points[n] - center) > radius)
        {
            R.emplace_back(points[n]);
            Welzl(points, R, n);
            R.pop_back();
        }
        ++n;
    }
};


// Initialisation of stuff.
void Init()
{
    int n = 5;  // nr. points
    vector<CD> points(n);  // 'n' given points.
    auto rng = default_random_engine();
    shuffle(begin(points), end(points), rng);

    // Points which lie on the current circle's boundary.
    // If we've found 3 of them, we can stop, since we can form a unique circle from 3 points.
    vector<CD> R;
    
    Welzl(points, R, n);
}


// OR:
void Welzl2(const int n, const int size_R, vector<CD> &R, const vector<CD> &points)
{
    if (n == 0 && size_R == 2)
    {
        center = (R[0] + R[1]) / 2.0;
        // Distance from one of the 2 points to the center, this distance being
        // caclculated as the length of the vector 'center -> R[0]'.
        radius = length(R[0] - center);
    }
    else if (size_R == 3)
    {
        tie(radius, center) = find_circle(R[0], R[1], R[2]);
    }
    else if (n == 0)
    {
        center = radius = 0;
        if (!R.empty())
        {
            center = R[0];
        }
    }
    else
    {
        Welzl2(n - 1, size_R, R, points);  // Find circle enclosing n - 1 points.

        // If the point 'points[n - 1]' (some random point) is *NOT* within the circle
        // (and *NOT* on its boundary either), then we extend the circle such that the
        // point will lie on its boundary (i.e. we add it to the array of points which lie
        // on the boundary of the current circle (this array being named 'R')).
        if (length(points[n - 1] - center) > radius)
        {
            R[size_R] = points[n - 1];  // "Put" the point on the circle's boundary.

            // Find circle enclosing n - 1 points (like above), this
            // time having added the random point on its boundary (having
            // *extended* the circle to have this random point on its boundary,
            // i.e. having made it "*BIGGER*", ... kind of).
            Welzl2(n - 1, size_R + 1, R, points);
        }
    }
}


void Init2()
{
    int n = 5;  // nr. points
    vector<CD> points(n);
    mt19937 rng(chrono::high_resolution_clock::now().time_since_epoch().count());
    shuffle(begin(points), end(points), rng);

    // Points which lie on the current circle's boundary.
    // If we've found 3 of them, we can stop, since we can form a unique circle from 3 points.
    vector<CD> R(3);

    Welzl2(n, 0, R, points);
}

