#include <cctype>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> letterCasePermutation(string s) {
        vector<string> result;
        dfs(0, s, result);
        return result;
    }

private:
    void dfs(size_t index, string& s, vector<string>& result) {
        if (index == s.size()) {
            result.push_back(s);
            return;
        }
        dfs(index + 1, s, result);
        if (isalpha(static_cast<unsigned char>(s[index]))) {
            s[index] ^= 32;
            dfs(index + 1, s, result);
            s[index] ^= 32; 
        }
    }
};
