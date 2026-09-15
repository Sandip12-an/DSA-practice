#include <string>
#include <vector>
#include <algorithm>

class Solution {
private:
    // Helper function to check if a substring is a palindrome
    bool isPalindrome(const std::string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right]) {
                return false;
            }
            left++;
            right--;
        }
        return true;
    }

public:
    int maxPalindromes(std::string s, int k) {
        int n = s.length();

        std::vector<int> dp(n + 1, 0);
        
        for (int i = 1; i <= n; ++i) {

            dp[i] = dp[i - 1];
            
            // Option 2: Check for a valid palindrome of length k ending at index i-1
            if (i >= k && isPalindrome(s, i - k, i - 1)) {
                dp[i] = std::max(dp[i], dp[i - k] + 1);
            }
            
            // Option 3: Check for a valid palindrome of length k + 1 ending at index i-1
            if (i >= k + 1 && isPalindrome(s, i - k - 1, i - 1)) {
                dp[i] = std::max(dp[i], dp[i - k - 1] + 1);
            }
        }
        
        return dp[n];
    }
};
