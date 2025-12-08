#include <cstddef>
#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm>
#include <map>
#include <set>
#endif

#include "dict-eng.h"
#include "wordle.h"
using namespace std;

// Add prototypes of helper functions here
bool validWord(const string &word, const std::set<std::string> &dict);
void getWords(std::string &in, std::string &floating, const std::set<std::string> &dict, std::set<std::string> &result, size_t modifyingLoc = 0);

// Definition of primary wordle function
std::set<std::string> wordle(const std::string &in, const std::string &floating, const std::set<std::string> &dict)
{
  // Add your code here
  set<string> result;
  std::string inCopy = in;
  std::string floatingCopy = floating;
  getWords(inCopy, floatingCopy, dict, result);
  return result;
}

// Define any helper functions here
bool validWord(const string &word, const std::set<std::string> &dict) {
  if (dict.find(word) == dict.end()) {
    return false;
  }
  return true;
}

void getWords(std::string &in, std::string &floating, const std::set<std::string> &dict, std::set<std::string> &result, size_t modifyingLoc) {

  if ((in.size() - modifyingLoc) < floating.size()) { // return if out of bounds or floating string size is greater than remaining string size
    return;
  }

  if (floating.size() == 0 && modifyingLoc == in.size()) { // check valid only if reach the end and all floating letters are used
    if(validWord(in, dict)) {
      result.insert(in);
      return;
    }
  }

  if(modifyingLoc == in.size()) { // reach the end but floating letters are not used up
    return;
  }



  if (in[modifyingLoc] != '-') { // need not to be changed
    getWords(in, floating, dict, result, modifyingLoc + 1);
    return;
  }
    
  for(char currChar = 'a'; currChar <= 'z'; currChar++) {
    size_t pos = floating.find(currChar);
    if (pos != std::string::npos) {
      floating.erase(pos, 1);
    }
    in[modifyingLoc] = currChar;
    getWords(in, floating, dict, result, modifyingLoc + 1);

    // backtrack
    if (pos != std::string::npos) { // put the character back to floating string
      floating.insert(pos, 1, currChar);
    }
    in[modifyingLoc] = '-'; // reset the character
  }
}
