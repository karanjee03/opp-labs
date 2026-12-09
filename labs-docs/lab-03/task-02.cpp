
#include <iostream>
#include <string>
using namespace std;

void inputStudents(string names[], float cgpa[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter name of student " << i + 1 << ": ";
        cin >> names[i];

        cout << "Enter CGPA: ";
        cin >> cgpa[i];
    }
}

string findTopper(string names[], float cgpa[], int n)
{
    int highest = 0;

    for (int i = 1; i < n; i++)
    {
        if (cgpa[i] > cgpa[highest])
        {
            highest = i;
        }
    }

    return names[highest];
}

int main()
{
    string names[100];
    float cgpa[100];

    int n;

    cout << "Enter number of students: ";
    cin >> n;

    if (n <= 0 || n > 100)
    {
        cout << "Invalid number of students.";
        return 0;
    }

    inputStudents(names, cgpa, n);

    string topper = findTopper(names, cgpa, n);

    cout << "\nTopper of the class is: " << topper;

    return 0;
}
