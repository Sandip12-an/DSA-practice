class Solution {
public:
    int countSubstrings(string s) {
        int count = 0;
        int n = s.length();
        
        for (int i = 0; i < n; i++) {
            expandAroundCenter(s, i, i, count);

            expandAroundCenter(s, i, i + 1, count);
        }
        
        return count;
    }

private:
    void expandAroundCenter(const string& s, int left, int right, int& count) {
        while (left >= 0 && right < s.length() && s[left] == s[right]) {
            count++;
            left--;
            right++;
        }
    }
};