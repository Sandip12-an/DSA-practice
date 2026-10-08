#include <vector>
#include <numeric>
#include <algorithm>

class Solution {
private:
    bool canSplit(const std::vector<int>& nums, int k, int maxSumLimit) {
        int subarrayCount = 1;
        int currentSubarraySum = 0;

        for (int num : nums) {
            if (currentSubarraySum + num > maxSumLimit) {
                subarrayCount++;
                currentSubarraySum = num; 
                
                if (subarrayCount > k) {
                    return false;
                }
            } else {
                currentSubarraySum += num;
            }
        }

        return subarrayCount <= k;
    }

public:
    int splitArray(std::vector<int>& nums, int k) {
        int low = *std::max_element(nums.begin(), nums.end());
        
        long long high = std::accumulate(nums.begin(), nums.end(), 0LL);
        long long ans = high;

        while (low <= high) {
            int mid = low + (high - low) / 2; 

            if (canSplit(nums, k, mid)) {
                ans = mid;        
                high = mid - 1;   
            } else {
                low = mid + 1;    
            }
        }

        return ans;
    }
};
