#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) {
            return intersection(nums2, nums1);
        }

        unordered_set<int> pool(nums1.begin(), nums1.end());
        vector<int> result;

        for (int num : nums2) {
            if (pool.erase(num)) {
                result.push_back(num);
            }
        }

        return result;
    }
};
