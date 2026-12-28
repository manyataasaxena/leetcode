#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // 1. Record illumination intervals using a difference array
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        // 2. Sweep with prefix sum and greedily cover runs of unlit positions
        int lit = 0;
        int darkRun = 0;
        int added = 0;

        for (int i = 0; i < n; ++i) {
            lit += diff[i];
            if (lit == 0) {
                darkRun++;
            } else if (darkRun > 0) {
                added += (darkRun + 2) / 3;
                darkRun = 0;
            }
        }

        if (darkRun > 0) {
            added += (darkRun + 2) / 3;
        }

        return added;
    }
};