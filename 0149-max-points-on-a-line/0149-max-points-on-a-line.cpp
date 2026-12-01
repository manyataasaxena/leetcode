#include <vector>
#include <unordered_map>
#include <numeric>
#include <algorithm>
#include <cstdint>

using namespace std;

class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        if (n <= 2) return n;

        int maxCount = 1;

        for (int i = 0; i < n; ++i) {
            // Early exit if remaining points cannot beat maxCount
            if (n - i <= maxCount) break;

            unordered_map<uint64_t, int> slopeCount;
            int localMax = 0;

            for (int j = i + 1; j < n; ++j) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                int g = gcd(dx, dy);
                dx /= g;
                dy /= g;

                // Normalize sign so opposite directions map to the same slope
                if (dx < 0 || (dx == 0 && dy < 0)) {
                    dx = -dx;
                    dy = -dy;
                }

                // Pack normalized (dx, dy) pair into a single 64-bit key
                uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(dx)) << 32) |
                               static_cast<uint32_t>(dy);

                localMax = max(localMax, ++slopeCount[key]);
            }

            maxCount = max(maxCount, localMax + 1);
        }

        return maxCount;
    }
};