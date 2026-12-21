#include <string>
#include <cstring>
#include <cctype>

using namespace std;

class Solution {
private:
    bool visited[41][41][2001];

    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        int n = s1.length();
        int m = s2.length();

        if (i == n && j == m) {
            return diff == 0;
        }

        // Only need to track failed states; if true, we immediately bubble up
        if (visited[i][j][diff + 1000]) {
            return false;
        }
        visited[i][j][diff + 1000] = true;

        // Case 1: s1[i] is a digit — try parsing 1, 2, or 3 consecutive digits
        if (i < n && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val, s1, s2)) {
                    return true;
                }
            }
            return false;
        }

        // Case 2: s2[j] is a digit — try parsing 1, 2, or 3 consecutive digits
        if (j < m && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < m && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - val, s1, s2)) {
                    return true;
                }
            }
            return false;
        }

        // Case 3: Both are at letters (or end of string) with balanced wildcards
        if (diff == 0) {
            if (i < n && j < m && s1[i] == s2[j]) {
                return dfs(i + 1, j + 1, 0, s1, s2);
            }
            return false;
        }

        // Case 4: s1 has remaining wildcards to consume a letter from s2
        if (diff > 0 && j < m) {
            return dfs(i, j + 1, diff - 1, s1, s2);
        }

        // Case 5: s2 has remaining wildcards to consume a letter from s1
        if (diff < 0 && i < n) {
            return dfs(i + 1, j, diff + 1, s1, s2);
        }

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(visited, false, sizeof(visited));
        return dfs(0, 0, 0, s1, s2);
    }
};