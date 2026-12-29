#include <array>
#include <string>
#include <string_view>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) {
            return {};
        }

        static constexpr array<string_view, 8> keypad = {
            "abc",  // 2
            "def",  // 3
            "ghi",  // 4
            "jkl",  // 5
            "mno",  // 6
            "pqrs", // 7
            "tuv",  // 8
            "wxyz"  // 9
        };

        vector<string> result;
        string path;
        path.reserve(digits.size());

        dfs(0, digits, keypad, path, result);
        return result;
    }

private:
    void dfs(size_t index, const string& digits,
             const array<string_view, 8>& keypad,
             string& path, vector<string>& result) {
        if (index == digits.size()) {
            result.push_back(path);
            return;
        }

        string_view letters = keypad[digits[index] - '2'];
        for (char ch : letters) {
            path.push_back(ch);
            dfs(index + 1, digits, keypad, path, result);
            path.pop_back();
        }
    }
};
