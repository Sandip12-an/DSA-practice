class Solution {
public:
    int getNext(vector<int>& nums, int i) {
        int n = nums.size();
        return ((i + nums[i]) % n + n) % n;
    }

    bool circularArrayLoop(vector<int>& nums) {
        int n = nums.size();

        for (int i = 0; i < n; ++i) {
            
            if (nums[i] == 0) continue;

            int slow = i;
            int fast = i;
            while (nums[slow] * nums[getNext(nums, fast)] > 0 && 
                   nums[slow] * nums[getNext(nums, getNext(nums, fast))] > 0) {
                
                slow = getNext(nums, slow);
                fast = getNext(nums, getNext(nums, fast));

                if (slow == fast) {
                    
                    if (slow == getNext(nums, slow)) {
                        break; 
                    }
                    return true;
                }
            }
            slow = i;
            int sign = nums[i];
            while (sign * nums[slow] > 0) {
                int nextIndex = getNext(nums, slow);
                nums[slow] = 0;
                slow = nextIndex;
            }
        }

        return false;
    }
};
