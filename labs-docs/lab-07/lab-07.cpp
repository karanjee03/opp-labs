#include <iostream>
#include <string>

// Calculates the GCD of two integers.
int gcd(int a, int b)
{
    int r;
    while (b != 0)
    {
        r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// Calculates the LCM of two integers.
int lcm(int a, int b)
{
    return a / gcd(a, b) * b;
}

using namespace std;

/*
    Class: fraction
    Purpose:
    Represents a rational number using a numerator and denominator, with non-zero denominator have default: 1.
    Provides constructors, getters, setters, arithmetic operators,
    comparison operators, type conversions, and utility functions.
*/
class fraction
{
private:
    // Stores the numerator of the fraction.
    int numerator = 0;

    // Stores the denominator of the fraction.
    int denominator = 1;

public:
    // Returns the numerator.
    int getNumerator() const
    {
        return this->numerator;
    }

    // Returns the denominator.
    int getDenominator() const
    {
        return this->denominator;
    }

    // Sets the numerator.
    void setNumerator(int value)
    {
        this->numerator = value;
    }

    // Sets the denominator.
    void setDenominator(int value)
    {
        this->denominator = value;
    }

    // Sets both numerator and denominator.
    void setFraction(int num, int den)
    {
        this->numerator = num;
        this->denominator = den;
    }

    // Default constructor.
    fraction()
    {
        this->numerator = 0;
        this->denominator = 1;
    }

    // Constructs a fraction from a numerator and denominator.
    fraction(int num, int den)
    {
        this->numerator = num;
        this->denominator = den;
    }

    // Constructs a fraction from an integer.
    fraction(int value)
    {
        this->numerator = value;
        this->denominator = 1;
    }

    // Destructor.
    ~fraction()
    {
        // SIR IDREES COMMENT: it just output, destructed (n, d)
        cout << "\nDestructed : (" << this->numerator << ", " << this->denominator << ")";
    }

    // Checks whether the fraction is valid, has non-zero denominator.
    bool isValid() const
    {
        if (this->denominator == 0)
            return false;
        else
            return true;
    }

    // Checks whether the fraction equals zero.
    bool isZero() const
    {
        if (this->numerator == 0)
            return true;
        else
            return false;
    }

    // Checks whether the fraction is positive.
    bool isPositive() const
    {
        if ((this->numerator >= 0 && this->denominator > 0) || (this->numerator <= 0 && this->denominator < 0))
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    // Checks whether the fraction is negative.
    bool isNegative() const
    {
        if ((this->numerator > 0 && this->denominator < 0) || (this->numerator < 0 && this->denominator > 0))
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    // Checks whether the fraction represents an integer.
    bool isInteger() const
    {
        if ((this->numerator % this->denominator) == 0)
            return true;
        else
            return false;
    }

    // Simplifies the fraction, divide both n & d with their gcd.
    void simplify()
    {
        if (this->denominator == 0)
            return;

        if (this->denominator < 0)
        {
            this->numerator = -this->numerator;
            this->denominator = -this->denominator;
        }

        int a = this->numerator;
        int b = this->denominator;
        if (a < 0)
            a = -a;
        if (b < 0)
            b = -b;

        int g = gcd(a, b);
        this->numerator /= g;
        this->denominator /= g;
    }

    // Returns the fraction as a double.
    double toDouble() const
    {
        double f = static_cast<double>(this->numerator) / static_cast<double>(this->denominator);
        return f;
    }

    // Returns the fraction as a float.
    float toFloat() const
    {
        float f = static_cast<float>(this->numerator) / static_cast<float>(this->denominator);
        return f;
    }

    // Returns the reciprocal.
    fraction reciprocal() const
    {
        if (this->numerator == 0)
            return fraction(0, 1);

        return fraction(this->denominator, this->numerator);
    }

    // Returns the absolute value.
    fraction absolute() const
    {
        int n = this->numerator;
        int d = this->denominator;

        if (n < 0)
            n = -n;
        if (d < 0)
            d = -d;

        return fraction(n, d);
    }

    // Addition.
    fraction operator+(const fraction &other) const
    {
        fraction result(
            this->numerator * other.denominator + other.numerator * this->denominator,
            this->denominator * other.denominator);
        result.simplify();
        return result;
    }

    // Subtraction.
    fraction operator-(const fraction &other) const
    {
        fraction result(
            this->numerator * other.denominator - other.numerator * this->denominator,
            this->denominator * other.denominator);
        result.simplify();
        return result;
    }

    // Multiplication.
    fraction operator*(const fraction &other) const
    {
        fraction result(this->numerator * other.numerator,
                       this->denominator * other.denominator);
        result.simplify();
        return result;
    }

    // Division.
    fraction operator/(const fraction &other) const
    {
        if (other.numerator == 0)
            return fraction(0, 1);

        fraction result(this->numerator * other.denominator,
                       this->denominator * other.numerator);
        result.simplify();
        return result;
    }

    // Unary plus.
    fraction operator+() const
    {
        return *this;
    }

    // Unary minus.
    fraction operator-() const
    {
        fraction result(-this->numerator, this->denominator);
        result.simplify();
        return result;
    }

    // Equality comparison.
    bool operator==(const fraction &other) const
    {
        return this->numerator * other.denominator == other.numerator * this->denominator;
    }

    // Inequality comparison.
    bool operator!=(const fraction &other) const
    {
        return !(*this == other);
    }

    // Less-than comparison.
    bool operator<(const fraction &other) const
    {
        return this->numerator * other.denominator < other.numerator * this->denominator;
    }

    // Greater-than comparison.
    bool operator>(const fraction &other) const
    {
        return this->numerator * other.denominator > other.numerator * this->denominator;
    }

    // Less-than-or-equal comparison.
    bool operator<=(const fraction &other) const
    {
        return *this < other || *this == other;
    }

    // Greater-than-or-equal comparison.
    bool operator>=(const fraction &other) const
    {
        return *this > other || *this == other;
    }

    // Casts the fraction to double.
    operator double() const
    {
        double d = static_cast<double>(this->numerator) / static_cast<double>(this->denominator);
        return d;
    }

    // Casts the fraction to float.
    operator float() const
    {
        float d = static_cast<float>(this->numerator) / static_cast<float>(this->denominator);
        return d;
    }

    // Casts the fraction to int double.
    operator long double() const
    {
        long double d = static_cast<long double>(this->numerator) / static_cast<long double>(this->denominator);
        return d;
    }

    // Casts the fraction to int.
    explicit operator int() const
    {
        int n = this->numerator / this->denominator;
        return n;
    }

    // Casts the fraction to bool.
    explicit operator bool() const
    {
        if (this->numerator == 0)
            return false;
        else
            return true;
    }

    // Swaps this fraction with another.
    void swap(fraction &other) noexcept
    {
        fraction f;
        int n1 = (this)->numerator;
        int n2 = (&other)->numerator;
        int temp = n1;
        this->numerator = n2;
        other.numerator = temp;
        int d1 = (&other)->denominator;
        int d2 = (this)->denominator;
        temp = d1;
        this->denominator = d2;
        other.denominator = temp;
    }

    // Adds an integer to a fraction.
    friend fraction operator+(const fraction &rhs, int lhs);
    // Compares an integer and a fraction for equality.
    friend bool operator==(int lhs, const fraction &rhs);
    friend bool operator!=(int lhs, const fraction &rhs);
    friend istream &operator>>(istream &in, fraction &value);
};

fraction operator+(const fraction &rhs, int lhs)
{
    fraction result(rhs.numerator + lhs * rhs.denominator,
                   rhs.denominator);
    result.simplify();
    return result;
}
bool operator==(int lhs, const fraction &rhs)
{
    return lhs * rhs.denominator == rhs.numerator;
}

// Compares an integer and a fraction for inequality.
bool operator!=(int lhs, const fraction &rhs)
{
    return !(lhs == rhs);
}
// Writes the fraction to an output stream.
ostream &operator<<(ostream &out, const fraction &value)
{
    out << value.getNumerator() << "/" << value.getDenominator();
    return out;
}

// Reads a fraction from an input stream.
istream &operator>>(istream &in, fraction &value)
{
    char slash;
    int num, den;
    in >> num >> slash >> den;
    value.setFraction(num, den);
    return in;
}

// Adds an integer to a fraction.
fraction operator+(int lhs, const fraction &rhs)
{
    fraction result(lhs * rhs.getDenominator() + rhs.getNumerator(),
                   rhs.getDenominator());
    result.simplify();
    return result;
}

// Creates a fraction from two integers.
fraction makeFraction(int num, int den)
{
    return fraction(num, den);
}

// Returns the zero fraction.
fraction zero()
{
    return fraction(0, 1);
}

// Returns the fraction representing one.
fraction one()
{
    return fraction(1, 1);
}

// Returns the smaller of two fractions.
fraction min(const fraction &a, const fraction &b)
{
    if (a.getNumerator() * b.getDenominator() <=
        b.getNumerator() * a.getDenominator())
        return a;

    return b;
}

// Returns the larger of two fractions.
fraction max(const fraction &a, const fraction &b)
{
    if (a.getNumerator() * b.getDenominator() >=
        b.getNumerator() * a.getDenominator())
        return a;

    return b;
}
// Parses a fraction from a string.
fraction parse(const string &value)
{
    size_t pos = value.find('/');

    if (pos == string::npos)
        return fraction(stoi(value), 1);

    int num = stoi(value.substr(0, pos));
    int den = stoi(value.substr(pos + 1));

    return fraction(num, den);
}

// Demonstrates the class interface.
// Function bodies must be implemented before runtime testing.

int main()
{
    cout << "========== FRACTION CLASS TESTING ==========\n\n";

    // 1. Constructors
    fraction f1;
    fraction f2(3, 4);
    fraction f3(5);
    fraction f4(-6, 8);

    cout << "1. CONSTRUCTORS\n";
    cout << "Default fraction: " << f1 << '\n';
    cout << "Fraction (3, 4): " << f2 << '\n';
    cout << "Fraction (5): " << f3 << '\n';
    cout << "Fraction (-6, 8): " << f4 << "\n\n";

    // 2. Getters
    int numerator = f2.getNumerator();
    int denominator = f2.getDenominator();

    cout << "2. GETTERS\n";
    cout << "Numerator: " << numerator << '\n';
    cout << "Denominator: " << denominator << "\n\n";

    // 3. Setters
    f1.setNumerator(7);
    f1.setDenominator(9);

    cout << "3. SETTERS\n";
    cout << "After setting numerator and denominator: "
         << f1 << '\n';

    f1.setFraction(10, 15);
    cout << "After setFraction(10, 15): " << f1 << "\n\n";

    // 4. Validity and sign checks
    fraction positive(3, 4);
    fraction negative(-3, 4);
    fraction zeroFraction(0, 5);
    fraction integerFraction(8, 4);

    bool valid = positive.isValid();
    bool isZero = zeroFraction.isZero();
    bool isPositive = positive.isPositive();
    bool isNegative = negative.isNegative();
    bool isInteger = integerFraction.isInteger();

    cout << "4. VALIDITY AND SIGN CHECKS\n";
    cout << "Positive fraction valid: " << valid << '\n';
    cout << "Zero fraction is zero: " << isZero << '\n';
    cout << "Positive fraction is positive: " << isPositive << '\n';
    cout << "Negative fraction is negative: " << isNegative << '\n';
    cout << "8/4 is an integer: " << isInteger << "\n\n";

    // 5. Simplification
    fraction f5(12, 18);
    f5.simplify();

    cout << "5. SIMPLIFICATION\n";
    cout << "Simplified 12/18: " << f5 << "\n\n";

    // 6. Type conversion functions
    double doubleValue = f2.toDouble();
    float floatValue = f2.toFloat();

    cout << "6. TYPE CONVERSION FUNCTIONS\n";
    cout << "As double: " << doubleValue << '\n';
    cout << "As float: " << floatValue << "\n\n";

    // 7. Reciprocal and absolute value
    fraction f6(-3, 4);

    fraction reciprocalValue = f6.reciprocal();
    fraction absoluteValue = f6.absolute();

    cout << "7. RECIPROCAL AND ABSOLUTE VALUE\n";
    cout << "Original fraction: " << f6 << '\n';
    cout << "Reciprocal: " << reciprocalValue << '\n';
    cout << "Absolute value: " << absoluteValue << "\n\n";

    // 8. Arithmetic operators
    fraction a(1, 2);
    fraction b(1, 3);

    fraction sum = a + b;
    fraction difference = a - b;
    fraction product = a * b;
    fraction quotient = a / b;

    cout << "8. ARITHMETIC OPERATORS\n";
    cout << a << " + " << b << " = " << sum << '\n';
    cout << a << " - " << b << " = " << difference << '\n';
    cout << a << " * " << b << " = " << product << '\n';
    cout << a << " / " << b << " = " << quotient << '\n';

    // 9. Unary operators
    fraction unaryPlus = +a;
    fraction unaryMinus = -a;

    cout << "\n9. UNARY OPERATORS\n";
    cout << "Unary plus: " << unaryPlus << '\n';
    cout << "Unary minus: " << unaryMinus << "\n\n";

    // 10. Comparison operators
    fraction c(1, 2);
    fraction d(2, 3);

    bool equal = (c == d);
    bool notEqual = (c != d);
    bool less = (c < d);
    bool greater = (c > d);
    bool lessEqual = (c <= d);
    bool greaterEqual = (c >= d);

    cout << "10. COMPARISON OPERATORS\n";
    cout << c << " == " << d << " : " << equal << '\n';
    cout << c << " != " << d << " : " << notEqual << '\n';
    cout << c << " <  " << d << " : " << less << '\n';
    cout << c << " >  " << d << " : " << greater << '\n';
    cout << c << " <= " << d << " : " << lessEqual << '\n';
    cout << c << " >= " << d << " : " << greaterEqual << "\n\n";

    // 11. Type conversion operators
    double convertedDouble = static_cast<double>(a);
    float convertedFloat = static_cast<float>(a);
    long double convertedLongDouble = static_cast<long double>(a);
    int convertedInt = static_cast<int>(a);
    bool convertedBool = static_cast<bool>(a);

    cout << "11. TYPE CONVERSION OPERATORS\n";
    cout << "As double: " << convertedDouble << '\n';
    cout << "As float: " << convertedFloat << '\n';
    cout << "As long double: " << convertedLongDouble << '\n';
    cout << "As int: " << convertedInt << '\n';
    cout << "As bool: " << convertedBool << "\n\n";

    // 12. Swap
    fraction swapA(1, 2);
    fraction swapB(3, 4);

    swapA.swap(swapB);

    cout << "12. SWAP\n";
    cout << "First fraction after swap: " << swapA << '\n';
    cout << "Second fraction after swap: " << swapB << "\n\n";

    // 13. Integer and fraction operations
    fraction integerSum = 2 + a;

    bool integerEqual = (2 == fraction(2, 1));
    bool integerNotEqual = (2 != a);

    cout << "13. INTEGER AND FRACTION OPERATIONS\n";
    cout << "2 + " << a << " = " << integerSum << '\n';
    cout << "2 == 2/1: " << integerEqual << '\n';
    cout << "2 != 1/2: " << integerNotEqual << "\n\n";

    // 14. Stream input
    fraction inputFraction;

    cout << "14. STREAM INPUT\n";
    cout << "Enter a fraction (for example, 3/5): ";

    cin >> inputFraction;

    cout << "You entered: " << inputFraction << "\n\n";

    // 15. Helper functions
    fraction made = makeFraction(4, 6);
    fraction zeroValue = zero();
    fraction oneValue = one();
    fraction minimum = min(a, b);
    fraction maximum = max(a, b);

    cout << "15. HELPER FUNCTIONS\n";
    cout << "makeFraction(4, 6): " << made << '\n';
    cout << "zero(): " << zeroValue << '\n';
    cout << "one(): " << oneValue << '\n';
    cout << "min(" << a << ", " << b << "): " << minimum << '\n';
    cout << "max(" << a << ", " << b << "): " << maximum << "\n\n";

    // 16. Parse a fraction from a string
    string fractionString = "7/8";
    fraction parsed = parse(fractionString);

    cout << "16. PARSE\n";
    cout << "Parsed \"" << fractionString << "\": "
         << parsed << "\n\n";

    cout << "========== TESTING COMPLETE ==========\n";

    return 0;
}
