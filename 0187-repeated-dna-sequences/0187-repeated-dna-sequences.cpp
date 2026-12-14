#include <vector>
#include <string>
#include <bitset>

using namespace std;

class Solution {
private:
    int encodeChar(char c) {
        switch (c) {
            case 'A': return 0; // 00
            case 'C': return 1; // 01
            case 'G': return 2; // 10
            case 'T': return 3; // 11
            default:  return 0;
        }
    }

public:
    vector<string> findRepeatedDnaSequences(string s) {
        int n = s.length();
        if (n <= 10) return {};

        bitset<(1 << 20)> seenOnce;
        bitset<(1 << 20)> seenTwice;
        vector<string> result;

        int mask = 0;
        const int twentyBitsMask = (1 << 20) - 1;

        for (int i = 0; i < n; ++i) {
            // Shift left by 2 bits, keep lowest 20 bits, and append current nucleotide
            mask = ((mask << 2) | encodeChar(s[i])) & twentyBitsMask;

            if (i >= 9) {
                if (seenOnce.test(mask)) {
                    if (!seenTwice.test(mask)) {
                        result.push_back(s.substr(i - 9, 10));
                        seenTwice.set(mask);
                    }
                } else {
                    seenOnce.set(mask);
                }
            }
        }

        return result;
    }
};