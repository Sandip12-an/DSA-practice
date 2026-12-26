#include <algorithm>
#include <deque>
#include <vector>

using namespace std;

class Solution {
public:
    int constrainedSubsetSum(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> dp(n);
        deque<int> dq; 
        int ans = nums[0];

        for (int i = 0; i < n; ++i) {
            while (!dq.empty() && i - dq.front() > k) {
                dq.pop_front();
            }
            int bestPrev = dq.empty() ? 0 : max(0, dp[dq.front()]);
            dp[i] = nums[i] + bestPrev;
            ans = max(ans, dp[i]);
            while (!dq.empty() && dp[dq.back()] <= dp[i]) {
                dq.pop_back();
            }
            if (dp[i] > 0) {
                dq.push_back(i);
            }
        }

        return ans;
    }
};
