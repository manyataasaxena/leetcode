#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Collect non-zero frequencies
        vector<int> counts;
        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }

        int distinct = counts.size();
        if (distinct <= k) {
            return 0;
        }

        // Sort frequencies ascending to delete the smallest groups first
        sort(counts.begin(), counts.end());

        int deletions = 0;
        int toRemove = distinct - k;
        for (int i = 0; i < toRemove; ++i) {
            deletions += counts[i];
        }

        return deletions;
    }
};