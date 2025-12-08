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

  /*
  // Keep this inefficient method here so I can remember the mistake.
  // This method seems the same as the current method, trying to prune the case when more floating 
  // letters are more than the remaining slots, but this method only consider the remaining "slots"
  // instead of "character '-'", so if there is a in input has a lot of fixed slots at the end, it 
  // will be considered as "empty" by this method, so it will take a lot more time processing wrong branches.
  // So, we should only consider the '-' character, like the currently using method.
  if ((in.size() - modifyingLoc) < floating.size()) { // return if out of bounds or floating string size is greater than remaining string size
    return;
  }
  */

  // check if the remaining '-' character is less than the floating letters, if yes, prune.
  size_t dashesRemaining = 0;
  for(size_t i = modifyingLoc; i < in.size(); i++) {
    if(in[i] == '-') {
      dashesRemaining++;
    }
  }
  if (dashesRemaining < floating.size()) { // not enough open slots for floating letters
    return;
  }
  // only validify the vocabulary when no floating letter remains and the whole vocab has filled
  if (floating.size() == 0 && modifyingLoc == in.size()) {
    if(validWord(in, dict)) {
      result.insert(in);
      return;
    }
  }
  // prune the branch when the whole vocab has filled but vocab is not valid or floating letters are not used up
  if(modifyingLoc == in.size()) {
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