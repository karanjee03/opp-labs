#ifndef TEXT_H
#define TEXT_H
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cstddef>

using namespace std;


class Text
{
public:

Text();
friend ostream& operator << (ostream& outs, Text& string1);
friend Text operator + (Text A, Text B);
friend Text operator + (Text A, string B);
friend Text& operator + (Text A, const char* B);
Text(Text& object);
~Text();
Text& operator =(Text& object);

private:
string *value;
int length;

};


#endif

