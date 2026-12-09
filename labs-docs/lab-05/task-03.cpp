
#include <iostream>
using namespace std;

void addPolynomial(int p1[10], int p2[10], int result[10])
{
    for (int i = 0; i < 10; i++)
    {
        result[i] = p1[i] + p2[i];
    }
}

int evaluate(int p[10], int x)
{
    int result = 0;
    int power = 1;
    for (int i = 0; i < 10; i++)
    {
        result += p[i] * power;
        power = power * x;
    }
    return result;
}

void display(int p[10])
{
    for (int i = 9; i >= 0; i--)
    {
        cout << p[i] << " ";
    }
    cout << endl;
}

int main()
{
    int p1[10] = {4, 3, 2, 0, 0, 0, 0, 0, 0, 0};

    int p2[10] = {6, 5, 1, 0, 0, 0, 0, 0, 0, 0};

    int result[10];

    addPolynomial(p1, p2, result);

    cout << "First Polynomial Coefficients:\n";
    display(p1);

    cout << "Second Polynomial Coefficients:\n";
    display(p2);

    cout << "Result Coefficients:\n";
    display(result);

    cout << "\nResult at x = -2: "
         << evaluate(result, -2);

    int p3[10] = {-7, 1, -5, 0, 3, 0, 0, 0, 0, 0};

    cout << "\n\nPDF Example Polynomial:\n";

    cout << "P(0) = " << evaluate(p3, 0);

    cout << "\nP(-2) = " << evaluate(p3, -2);

    return 0;
}
