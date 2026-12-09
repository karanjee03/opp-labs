
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void display(int visitors[2][9][12], int gender, int month)
{
    int sum, average;

    cout << "\nGender: ";

    if (gender == 0)
        cout << "Male";
    else
        cout << "Female";

    cout << "\nMonth: " << month << endl;

    cout << "\nOutlet\tCount\t\tProgress\n";

    for (int i = 0; i < 9; i++)
    {
        sum = 0;

        for (int j = 0; j < 12; j++)
        {
            sum += visitors[gender][i][j];
        }

        average = sum / 12;

        cout << i << "\t"
             << visitors[gender][i][month - 1] << "\t\t";

        if (visitors[gender][i][month - 1] >= average)
            cout << "Above average";
        else
            cout << "Below average";

        cout << endl;
    }
}

int main()
{
    int visitors[2][9][12];


    srand(time(0));

    for (int g = 0; g < 2; g++)
    {
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 12; j++)
            {
                visitors[g][i][j] = rand() % 7000 + 1000;
            }
        }
    }

    int gender, month;

    cout << "Select Gender:\n";
    cout << "0. Male\n";
    cout << "1. Female\n";
    cin >> gender;

    cout << "Enter Month (1-12): ";
    cin >> month;

    if (gender < 0 || gender > 1 || month < 1 || month > 12)
    {
        cout << "Invalid input!";
        return 0;
    }

    display(visitors, gender, month);

    return 0;
}
