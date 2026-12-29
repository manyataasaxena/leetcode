#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> need(n, 0);
        for (const auto& e : edges) {
            int u = e[0];
            int v = e[1];
            need[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue; // Unreachable state

            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; ++i) {
                // Skip if node i is already placed
                if (mask & (1 << i)) continue;

                // Check if all dependencies of node i are satisfied
                if ((mask & need[i]) == need[i]) {
                    int newMask = mask | (1 << i);
                    dp[newMask] = max(dp[newMask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};