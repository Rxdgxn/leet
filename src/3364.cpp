#include "../include.h"

class Solution {
public:
    int minimumSumSubarray(vector<int>& nums, int l, int r) {
        const int n = nums.size();

        if (l - 1 >= n) {
            return -1;
        }

        int ret = INT_MAX;

        for (int i = 0; i <= n - l; i++) {
            int s = 0;

            for (int j = i; j < i + r && j < n; j++) {
                s += nums[j];

                if (j - i + 1 >= l && s > 0 && s < ret) {
                    ret = s;
                }
            }
        }

        return ret == INT_MAX ? -1 : ret;
    }
};