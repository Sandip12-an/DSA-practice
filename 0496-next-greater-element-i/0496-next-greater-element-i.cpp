#include <vector>
#include <stack>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> next_greater;
        stack<int> st;

        for (int i = nums2.size() - 1; i >= 0; --i) {
            int current = nums2[i];

            while (!st.empty() && st.top() <= current) {
                st.pop();
            }

            if (!st.empty()) {
                next_greater[current] = st.top();
            } else {
                next_greater[current] = -1;
            }

            st.push(current);
        }

        
        vector<int> ans;
        for (int num : nums1) {
            ans.push_back(next_greater[num]);
        }

        return ans;
    }
};
