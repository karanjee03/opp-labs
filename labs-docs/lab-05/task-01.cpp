
#include <iostream>
using namespace std;

void display(float marks[8][5], string programs[])
{
    cout << "\n\t";

    for (int i = 0; i < 8; i++)
        cout << "Sem" << i + 1 << "\t";

    cout << endl;

    for (int j = 0; j < 5; j++)
    {
        cout << programs[j] << "\t";

        for (int i = 0; i < 8; i++)
        {
            cout << marks[i][j] << "\t";
        }

        cout << endl;
    }
}
void maximum(float marks[8][5], string programs[])
{
    for (int j = 0; j < 5; j++)
    {
        float max = marks[0][j];

        for (int i = 1; i < 8; i++)
        {
            if (marks[i][j] > max)
                max = marks[i][j];
        }

        cout << "Maximum of " << programs[j]
             << " = " << max << endl;
    }
}

void minimum(float marks[8][5])
{
    for (int i = 0; i < 8; i++)
    {
        float min = marks[i][0];

        for (int j = 1; j < 5; j++)
        {
            if (marks[i][j] < min)
                min = marks[i][j];
        }

        cout << "Minimum of Semester " << i + 1
             << " = " << min << endl;
    }
}

void averages(float marks[8][5], string programs[])
{
    float sum, avg;

    cout << "\nSemester\t";

    for (int j = 0; j < 5; j++)
        cout << programs[j] << "\t";

    cout << "Average" << endl;

    for (int i = 0; i < 8; i++)
    {
        sum = 0;

        cout << i + 1 << "\t\t";

        for (int j = 0; j < 5; j++)
        {
            cout << marks[i][j] << "\t";
            sum += marks[i][j];
        }

        avg = sum / 5;

        cout << avg << endl;
    }

    cout << "Average\t\t";

    for (int j = 0; j < 5; j++)
    {
        sum = 0;

        for (int i = 0; i < 8; i++)
        {
            sum += marks[i][j];
        }

        avg = sum / 8;

        cout << avg << "\t";
    }

    cout << endl;
}

int main()
{
    float marks[8][5] =
    {
        {65.2, 60.5, 70.1, 55.8, 68.4},
        {62.3, 71.2, 59.5, 67.8, 64.1},
        {70.5, 66.4, 72.1, 61.5, 69.2},
        {68.2, 63.5, 65.4, 70.1, 60.8},
        {72.1, 69.5, 68.2, 64.3, 71.4},
        {59.5, 62.8, 67.3, 69.2, 65.1},
        {66.4, 70.2, 61.8, 72.5, 63.9},
        {71.5, 58.6, 69.4, 66.2, 70.8}
    };

    string programs[5] = {"CS", "CY", "IT", "DS", "SE"};

    cout << "\n1. Display Data\n";
    display(marks, programs);

    cout << "\n2. Maximum of Each Program\n";
    maximum(marks, programs);

    cout << "\n3. Minimum of Each Semester\n";
    minimum(marks);

    cout << "\n4. Averages\n";
    averages(marks, programs);

    return 0;
}
