#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string reverseWords(string s) {
        int n = s.length();

        // 1. Reverse the entire string
        reverse(s.begin(), s.end());

        int write = 0; // Index where the next valid character will be placed
        int read = 0;  // Index scanning the reversed string

        while (read < n) {
            // Skip spaces
            while (read < n && s[read] == ' ') read++;
            if (read >= n) break;

            // Add a single space before the next word (if not the first word)
            if (write > 0) {
                s[write++] = ' ';
            }

            // Copy the word to the 'write' position and track its start
            int wordStart = write;
            while (read < n && s[read] != ' ') {
                s[write++] = s[read++];
            }

            // 2. Reverse the individual word back to its original character order
            reverse(s.begin() + wordStart, s.begin() + write);
        }

        // 3. Trim excess trailing characters
        s.resize(write);
        return s;
    }
};