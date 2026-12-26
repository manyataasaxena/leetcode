#include <vector>

using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int state[101] = {0};

        for (int b : bulbs) {
            state[b] ^= 1; // Flip bulb state (0 -> 1, 1 -> 0)
        }

        vector<int> ans;
        for (int i = 1; i <= 100; ++i) {
            if (state[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};