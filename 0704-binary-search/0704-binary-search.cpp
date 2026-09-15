#include <vector>

class Solution {
public:
    int search(std::vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;

        while (left <= right) {
            // Using this instead of (left + right) / 2 to prevent integer overflow
            int mid = left + (right - left) / 2;

            // Check if the target is at the middle
            if (nums[mid] == target) {
                return mid; 
            }
            // If target is larger, ignore the left half
            else if (nums[mid] < target) {
                left = mid + 1;
            }
            // If target is smaller, ignore the right half
            else {
                right = mid - 1;
            }
        }

        // Target was not found in the array
        return -1;
    }
};
