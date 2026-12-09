#include <iostream>
#include <array>
using namespace std;

class Text
{
private:
    // char text[100];
    array<char, 100> text;

public:
    // Default constructor
    Text()
    {
        text[0] = '\0';
    }

    // Input text
    void input()
    {
        cout << "Enter text: ";
        cin.getline(text.data(), text.size());
    }

    istream& operator>>(istream &in)
    {
        in.getline(text.data(), text.size());
        return in;
    }
    // Display text
    void display()
    {
        cout << text.data() << endl;
    }

    // Find length
    int length()
    {
        int count = 0;

        while (text[count] != '\0')
        {
            count++;
        }

        return count;
    }

    // Copy another Text object
    void copy(Text t)
    {
        int i = 0;

        while (t.text[i] != '\0')
        {
            text[i] = t.text[i];
            i++;
        }

        text[i] = '\0';
    }

    // Compare two Text objects
    bool compare(Text t)
    {
        int i = 0;

        while (text[i] != '\0' && t.text[i] != '\0')
        {
            if (text[i] != t.text[i])
                return false;

            i++;
        }

        return text[i] == t.text[i];
    }

    // Concatenate another Text object
    void concatenate(Text t)
    {
        int i = length();
        int j = 0;

        while (t.text[j] != '\0' && i < 99)
        {
            text[i] = t.text[j];
            i++;
            j++;
        }

        text[i] = '\0';
    }
};

int main()
{
    Text t1, t2;

    cout << "First Text\n";
    t1.input();

    cout << "Second Text\n";
    t2.input();

    cout << "\nFirst Text: ";
    t1.display();

    cout << "Second Text: ";
    t2.display();

    cout << "\nLength of First Text: " << t1.length();

    cout << "\n\nComparing Texts: ";

    if (t1.compare(t2))
        cout << "Both are equal";
    else
        cout << "Both are different";

    Text t3;
    t3.copy(t1);

    cout << "\n\nCopied Text: ";
    t3.display();

    t1.concatenate(t2);

    cout << "After Concatenation: ";
    t1.display();

    return 0;
}
