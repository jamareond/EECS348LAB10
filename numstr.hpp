#ifndef NUMSTR_HPP
#define NUMSTR_HPP

#include <string>

// Check if s is a "valid double" by our class rules:
//  optional '+' or '-'
//  at least one digit in the integer part
//  optional '.' but if it exists, there must be at least one digit on each side
bool isValidDouble(const std::string& s);

// Turn a valid string-number into a simpler/canonical form:
//  - remove leading zeros in integer part (keep one '0')
//  - remove trailing zeros in fractional part
//  - remove the '.' if no fractional digits remain
//  - "-0" or "+0.0" becomes "0"
std::string normalizeDouble(const std::string& s);

// Add two valid number-strings (still all string math).
// Handles signs. Returns a normalized result string.
std::string addDoubleStrings(const std::string& a, const std::string& b);

// Compare magnitudes of two signless numbers (e.g. "12.3" vs "9.99").
// return: -1 if |a|<|b|, 0 if equal, 1 if |a|>|b|.
int compareMagnitude(const std::string& a, const std::string& b);

#endif
