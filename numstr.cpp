#include "numstr.hpp"
#include <cctype>
#include <algorithm>
#include <string>
using std::string;

// This helper splits a number-string into:
//   sign (+ or -),
//   integer part,
//   fractional part.
static void splitParts(const string& s, char& sign, string& intp, string& fracp) {
    size_t i = 0;
    sign = '+';

    // check for optional sign
    if (!s.empty() && (s[0] == '+' || s[0] == '-')) {
        sign = s[0];
        i = 1;
    }

    // find decimal point
    size_t dot = s.find('.', i);

    if (dot == string::npos) {
        // no decimal point
        intp = s.substr(i);
        fracp = "";
    } else {
        // has decimal point
        intp = s.substr(i, dot - i);
        fracp = s.substr(dot + 1);
    }
}

// remove extra zeros from integer and fractional parts
static void trimZeros(string& intp, string& fracp) {
    // remove leading zeros in integer part (keep at least one)
    while (intp.size() > 1 && intp[0] == '0') {
        intp.erase(0, 1);
    }

    // remove trailing zeros in fractional part
    while (!fracp.empty() && fracp.back() == '0') {
        fracp.pop_back();
    }
}

// validate if a string follows our double rules
bool isValidDouble(const string& s) {
    if (s.empty()) return false;

    size_t i = 0;

    // optional + or -
    if (s[i] == '+' || s[i] == '-') {
        i++;
        if (i >= s.size()) return false;
    }

    // integer part must have at least one digit
    size_t startInt = i;
    while (i < s.size() && std::isdigit((unsigned char)s[i])) {
        i++;
    }
    if (i == startInt) return false;  // no digits in integer part

    // optional decimal
    if (i < s.size() && s[i] == '.') {
        i++;  // skip '.'

        size_t startFrac = i;
        while (i < s.size() && std::isdigit((unsigned char)s[i])) {
            i++;
        }

        // must have at least one digit after '.'
        if (i == startFrac) return false;

        // can't have extra junk after fractional digits
        return i == s.size();
    }

    // if no '.', must be exactly at end
    return i == s.size();
}

// simplify a valid number string (strip zeros, remove useless sign, etc.)
string normalizeDouble(const string& s) {
    char sign;
    string intp, fracp;

    splitParts(s, sign, intp, fracp);
    trimZeros(intp, fracp);

    // if result is zero, just return "0"
    if (intp == "0" && fracp.empty()) return "0";

    string result;

    if (sign == '-') {
        result.push_back('-');
    }

    result += intp;

    if (!fracp.empty()) {
        result.push_back('.');
        result += fracp;
    }

    return result;
}

// compare absolute values of two positive number-strings
int compareMagnitude(const string& a, const string& b) {
    char sa, sb;
    string ai, af, bi, bf;

    splitParts(a, sa, ai, af);
    splitParts(b, sb, bi, bf);

    trimZeros(ai, af);
    trimZeros(bi, bf);

    // compare integer lengths
    if (ai.size() != bi.size())
        return (ai.size() < bi.size()) ? -1 : 1;

    // compare integer parts lexicographically
    if (ai != bi)
        return (ai < bi) ? -1 : 1;

    // pad fractional parts to same length
    size_t L = std::max(af.size(), bf.size());
    af.append(L - af.size(), '0');
    bf.append(L - bf.size(), '0');

    if (af != bf)
        return (af < bf) ? -1 : 1;

    return 0;
}

// add magnitudes (signless)
static string addMagnitudes(const string& a, const string& b) {
    char sa, sb;
    string ai, af, bi, bf;

    splitParts(a, sa, ai, af);
    splitParts(b, sb, bi, bf);

    // pad fractional lengths
    size_t Lf = std::max(af.size(), bf.size());
    af.append(Lf - af.size(), '0');
    bf.append(Lf - bf.size(), '0');

    // add fractional part
    string rf(Lf, '0');
    int carry = 0;

    for (int i = (int)Lf - 1; i >= 0; i--) {
        int d = (af[i] - '0') + (bf[i] - '0') + carry;
        rf[i] = char('0' + (d % 10));
        carry = d / 10;
    }

    // add integer part
    string ri;
    int i = (int)ai.size() - 1;
    int j = (int)bi.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int da = (i >= 0) ? ai[i] - '0' : 0;
        int db = (j >= 0) ? bi[j] - '0' : 0;

        int d = da + db + carry;
        ri.push_back(char('0' + (d % 10)));

        carry = d / 10;
        i--;
        j--;
    }

    std::reverse(ri.begin(), ri.end());

    while (!rf.empty() && rf.back() == '0')
        rf.pop_back();

    if (rf.empty()) return ri;
    return ri + "." + rf;
}

// subtract magnitudes (assume |a| >= |b|)
static string subMagnitudes(const string& a, const string& b) {
    char sa, sb;
    string ai, af, bi, bf;

    splitParts(a, sa, ai, af);
    splitParts(b, sb, bi, bf);

    size_t Lf = std::max(af.size(), bf.size());
    af.append(Lf - af.size(), '0');
    bf.append(Lf - bf.size(), '0');

    string rf(Lf, '0');
    int borrow = 0;

    // fractional subtraction
    for (int i = (int)Lf - 1; i >= 0; i--) {
        int da = (af[i] - '0') - borrow;
        int db = (bf[i] - '0');

        if (da < db) {
            da += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        rf[i] = char('0' + (da - db));
    }

    // integer subtraction
    string ri;
    int i = (int)ai.size() - 1;
    int j = (int)bi.size() - 1;

    while (i >= 0) {
        int da = (ai[i] - '0') - borrow;
        int db = (j >= 0) ? (bi[j] - '0') : 0;

        if (da < db) {
            da += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        ri.push_back(char('0' + (da - db)));
        i--;
        j--;
    }

    // remove leading zeros
    while (ri.size() > 1 && ri.back() == '0')
        ri.pop_back();
    std::reverse(ri.begin(), ri.end());

    while (!rf.empty() && rf.back() == '0')
        rf.pop_back();

    if (rf.empty()) return ri;
    return ri + "." + rf;
}

string addDoubleStrings(const string& a, const string& b) {
    // normalize both numbers
    string A = normalizeDouble(a);
    string B = normalizeDouble(b);

    if (A == "0") return B;
    if (B == "0") return A;

    bool negA = (A[0] == '-');
    bool negB = (B[0] == '-');

    string magA = negA ? A.substr(1) : A;
    string magB = negB ? B.substr(1) : B;

    if (negA == negB) {
        string mag = addMagnitudes(magA, magB);
        return negA ? "-" + mag : mag;
    }

    int cmp = compareMagnitude(magA, magB);

    if (cmp == 0) return "0";

    bool aGreater = (cmp > 0);
    string big   = aGreater ? magA : magB;
    string small = aGreater ? magB : magA;

    string mag = subMagnitudes(big, small);
    bool negResult = aGreater ? negA : negB;

    return negResult ? "-" + mag : mag;
}
