#include <vector>
#include <numeric>
#include <algorithm>

class Solution {
private:
    bool canShip(const std::vector<int>& weights, int days, int maxCapacity) {
        int currentDayCount = 1;
        int currentWeightSum = 0;

        for (int weight : weights) {
            if (currentWeightSum + weight > maxCapacity) {
                currentDayCount++;
                currentWeightSum = weight; 
                if (currentDayCount > days) {
                    return false;
                }
            } else {
                currentWeightSum += weight;
            }
        }

        return currentDayCount <= days;
    }

public:
    int shipWithinDays(std::vector<int>& weights, int days) {
        int low = *std::max_element(weights.begin(), weights.end());
        int high = std::accumulate(weights.begin(), weights.end(), 0);
        int ans = high;

        while (low <= high) {
            int mid = low + (high - low) / 2; 

            if (canShip(weights, days, mid)) {
                ans = mid;        
                high = mid - 1;  
            } else {
                low = mid + 1;    
            }
        }

        return ans;
    }
};
