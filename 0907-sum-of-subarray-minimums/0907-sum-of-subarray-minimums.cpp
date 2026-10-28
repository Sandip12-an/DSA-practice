#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        long long total_sum = 0;
        int MOD = 1e9 + 7;
        
        vector<long long> left(n), right(n);
        stack<int> st;

        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.top()] >= arr[i]) {
                st.pop();
            }
            left[i] = st.empty() ? (i + 1) : (i - st.top());
            st.push(i);
        }
        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }
            right[i] = st.empty() ? (n - i) : (st.top() - i);
            st.push(i);
        }

        for (int i = 0; i < n; ++i) {
            long long contribution = (left[i] * right[i]) % MOD;
            contribution = (contribution * arr[i]) % MOD;
            total_sum = (total_sum + contribution) % MOD;
        }

        return total_sum;
    }
};
