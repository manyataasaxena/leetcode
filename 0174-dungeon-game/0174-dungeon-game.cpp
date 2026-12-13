#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size();
        int n = dungeon[0].size();

        // dp[j] represents minimum health required upon entering column j in the current row
        vector<int> dp(n + 1, INT_MAX);
        dp[n - 1] = 1; // Minimum health needed right after rescuing the princess

        for (int i = m - 1; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                int minHealthOnExit = min(dp[j], dp[j + 1]);
                dp[j] = max(1, minHealthOnExit - dungeon[i][j]);
            }
        }

        return dp[0];
    }
};