#include <string>
#include <unordered_map>
#include <cstdlib>

using namespace std;

class Solution {
public:
    string fractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) return "0";

        string result;
        // Append '-' if signs differ
        if ((numerator < 0) ^ (denominator < 0)) {
            result += '-';
        }

        // Cast to long long before abs to avoid INT_MIN overflow
        long long num = llabs(static_cast<long long>(numerator));
        long long den = llabs(static_cast<long long>(denominator));

        // Append integer part
        result += to_string(num / den);
        long long rem = num % den;
        if (rem == 0) return result;

        // Fractional part
        result += '.';
        unordered_map<long long, int> seenRemainders;

        while (rem != 0) {
            if (seenRemainders.count(rem)) {
                result.insert(seenRemainders[rem], "(");
                result += ')';
                break;
            }

            seenRemainders[rem] = result.length();
            rem *= 10;
            result += to_string(rem / den);
            rem %= den;
        }

        return result;
    }
};