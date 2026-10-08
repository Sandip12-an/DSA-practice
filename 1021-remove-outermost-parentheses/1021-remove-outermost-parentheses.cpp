#include <string>

class Solution {
public:
    std::string removeOuterParentheses(std::string s) {
        std::string result = "";
        int count = 0;
        
        for (char c : s) {
            if (c == '(') {
                
                if (count > 0) {
                    result += c;
                }
                count++;
            } else {
                count--;
                if (count > 0) {
                    result += c;
                }
            }
        }
        
        return result;
    }
};
