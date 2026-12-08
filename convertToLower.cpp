#include"convertToLower.h"
#include<iostream>
#include<string>

// Programmer: Anhad Bhati
// Date: December 7, 2026
// Purpose: Takes input string and returns the string with first letter 
//          in lowercase. used for matching sample output (East -> east, etc.)
std::string convertToLower(const std::string& inputString)
{
  std::string outString = inputString;
  if(!outString.empty() && outString[0] >= 'A' && outString[0] <= 'Z')
  {
    outString[0] += ('a' - 'A');
  }
  return outString;
}