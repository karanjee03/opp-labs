
#include <iostream>
#include "text.h"


using namespace std;


Text::Text():length(0){

value=NULL;

}

Text::~Text(){
delete [] value;
}

Text::Text(Text& object){
value= new string[length];
length = object.length;
for(int i=0;i<length;i++){
value[i]=object.value[i];
}

}

Text& Text::operator = (Text& object){

if(this != &object) {
value= new string[object.length];
length = object.length;
for(int i=0;i<length;i++){
value[i]=object.value[i];
}
}

return *this;
}

ostream& operator << (ostream& outs, Text& string1){
for(int i = 0; i < string1.length; i++) {
outs<<string1.value[i] << " ";
}

return outs;
}

Text operator + (Text A, Text B){

Text temp;

temp.value=new string [A.length+B.length];

for(int i=0;i<A.length;i++){

temp.value[i]=A.value[i];
}
for(int i=A.length;i<B.length;i++){

temp.value[i]=A.value[i];
}

return temp;
}

Text operator + (Text A, string B){

Text temp;

temp.value=new string [A.length+1];

for(int i=0;i<A.length;i++){
temp.value[i]=A.value[i];
}

temp.value[A.length]=B;

return temp;

}

Text& operator + (Text A, const char* B){
//Textc operator + (Text A, const char* B){


//Text temp;
Text* temp = new Text();


(*temp).value=new string [A.length+1];
//temp.value=new string [A.length+1];

for(int i=0;i<A.length;i++){
(*temp).value[i]=A.value[i];
//temp.value[i]=A.value[i];
}
string temp1=B;

(*temp).value[A.length]=temp1;
//temp.value[A.length]=temp1;

return *temp;
//return temp;

}