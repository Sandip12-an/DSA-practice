#include <vector>
#include <algorithm>

class Solution {
private:
    
    bool canMakeBouquets(const std::vector<int>& bloomDay, int m, int k, int dayLimit) {
        int bouquetsCreated = 0;
        int adjacentFlowers = 0;

        for (int bloom : bloomDay) {
            if (bloom <= dayLimit) {
                adjacentFlowers++;
                
                if (adjacentFlowers == k) {
                    bouquetsCreated++;
                    adjacentFlowers = 0; 
                    if (bouquetsCreated >= m) {
                        return true;
                    }
                }
            } else {
                adjacentFlowers = 0;
            }
        }

        return bouquetsCreated >= m;
    }

public:
    int minDays(std::vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();

        if ((long long)m * k > n) {
            return -1;
        }

        int low = 1;
        int high = *std::max_element(bloomDay.begin(), bloomDay.end());
        int ans = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2; 

            if (canMakeBouquets(bloomDay, m, k, mid)) {
                ans = mid;        
                high = mid - 1;   
            } else {
                low = mid + 1;    
            }
        }

        return ans;
    }
};
