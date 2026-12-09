
#include <iostream>
#include <cmath>
using namespace std;

struct Point2D
{
    float x, y;
};

struct Line2D
{
    float a, b, c;
};

istream& operator>>(istream& in, Point2D& p)
{
    cout << "Enter x and y: ";
    in >> p.x >> p.y;
    return in;
}

ostream& operator<<(ostream& out, const Point2D& p)
{
    out << "(" << p.x << ", " << p.y << ")";
    return out;
}

// ================= Line

istream& operator>>(istream& in, Line2D& l)
{
    cout << "Enter a, b and c: ";
    in >> l.a >> l.b >> l.c;
    return in;
}

ostream& operator<<(ostream& out, const Line2D& l)
{
    out << l.a << "x + " << l.b << "y + " << l.c << " = 0";
    return out;
}

bool operator==(const Point2D& p1, const Point2D& p2)
{
    return (p1.x == p2.x && p1.y == p2.y);
}

bool operator!=(const Point2D& p1, const Point2D& p2)
{
    return !(p1 == p2);
}

float distance(const Point2D& p1, const Point2D& p2)
{
    return sqrt(pow(p2.x - p1.x, 2) +
                pow(p2.y - p1.y, 2));
}

bool pointOnLine(const Point2D& point, const Line2D& line)
{
    float result = line.a * point.x +
                   line.b * point.y + line.c;

    return (fabs(result) < 0.0001);
}

Point2D intersection(const Line2D& l1, const Line2D& l2)
{
    Point2D p;

    float determinant = l1.a * l2.b - l2.a * l1.b;

    if (fabs(determinant) < 0.0001)
    {
        p.x = 0;
        p.y = 0;
        cout << "Lines are parallel or identical.\n";
        return p;
    }

    p.x = (l1.b * l2.c - l2.b * l1.c) / determinant;
    p.y = (l1.c * l2.a - l2.c * l1.a) / determinant;

    return p;
}

int main()
{
    Point2D p1, p2;
    Line2D l1, l2;

    cout << "Enter first point:\n";
    cin >> p1;

    cout << "Enter second point:\n";
    cin >> p2;

    cout << "\nFirst Point: " << p1;
    cout << "\nSecond Point: " << p2;

    if (p1 == p2)
        cout << "\nBoth points are equal.";
    else
        cout << "\nPoints are not equal.";

    cout << "\nDistance: " << distance(p1, p2);

    cout << "\n\nEnter first line:\n";
    cin >> l1;

    cout << "Enter second line:\n";
    cin >> l2;

    cout << "\nFirst Line: " << l1;
    cout << "\nSecond Line: " << l2;

    if (pointOnLine(p1, l1))
        cout << "\nFirst point lies on first line.";
    else
        cout << "\nFirst point does not lie on first line.";

    Point2D result = intersection(l1, l2);

    cout << "\nIntersection Point: " << result;

    return 0;
}
