#include <iostream>
#include "util.h"
#include <cstdlib>

using namespace std;

//Range validation
int clampInt(int val, int minVal, int maxVal)
{
   if (val <= minVal)
       return minVal;
   if (val >= maxVal)
       return maxVal;
   
   return val;
}

//Clear screen
void clearScreen()
{
   #ifdef _WIN32
   system("cls");
   #else
   system("clear");
   #endif
}

//Print title
void printHeader(const char* title)
{
   if (title == nullptr)
       return;
   cout<<"=========================="<<endl;
   cout<<"        "<<title           <<endl;
   cout<<"=========================="<<endl;
}

//Compares string one by one 
bool stringEquals(const char* a, const char* b)
{
   if (a == nullptr && b == nullptr)
       return true;
   if (a == nullptr || b == nullptr)
       return false;
   
   int i = 0;
   while (!(a[i] =='\0' && b[i] =='\0'))
   {
      if (!(a[i] == b[i]))
          return false;

      if (a[i] == b[i])
          i++;
   }

   if (a[i] =='\0' && b[i] =='\0')
       return true;
   else 
       return false;
}

//Removes the spaces before and after the actual words not in between them.
void trimWhitespace(char* str)
{
   if (str == nullptr)
       return ;

   if (str[0] == '\0')
       return;

   int begin =0;
   while (str[begin] ==' ' || str[begin] =='\t' || str[begin] =='\n' || str[begin] =='\r')
        begin++;

    if (str[begin] =='\0') 
       {
          str[0] ='\0';
          return;
       }

    int last = begin;
    while (str[last] !='\0')
        last++;
    last--; 
       
    while (str[last] ==' ' || str[last] =='\t' || str[last] =='\n' || str[last] =='\r')
        last--;

    int j = 0;
    for (int i =begin; i <= last; i++) 
    {
        str[j] =str[i];
        j++;
    }    

     str[j] = '\0';
}



