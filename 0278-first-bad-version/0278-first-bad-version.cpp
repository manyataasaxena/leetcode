// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;

        while (left < right) {
            // Avoids integer overflow compared to (left + right) / 2
            int mid = left + (right - left) / 2;

            if (isBadVersion(mid)) {
                // mid could be the first bad version, so keep it in range
                right = mid;
            } else {
                // First bad version must be strictly after mid
                left = mid + 1;
            }
        }

        return left;
    }
};