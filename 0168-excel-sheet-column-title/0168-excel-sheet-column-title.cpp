#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string convertToTitle(int columnNumber) {
        string result;

        while (columnNumber > 0) {
            columnNumber--; // Adjust for 1-based indexing
            result.push_back('A' + (columnNumber % 26));
            columnNumber /= 26;
        }

        reverse(result.begin(), result.end());
        return result;
    }
};