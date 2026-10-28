#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string removeKdigits(string num, int k) {
        if (num.length() == k) return "0";
        
        string mystack = ""; 
        
        for (char digit : num) {
            while (!mystack.empty() && k > 0 && mystack.back() > digit) {
                mystack.pop_back();
                k--;
            }
            mystack.push_back(digit);
        }
        
        while (k > 0 && !mystack.empty()) {
            mystack.pop_back();
            k--;
        }
        
        int non_zero_idx = 0;
        while (non_zero_idx < mystack.length() && mystack[non_zero_idx] == '0') {
            non_zero_idx++;
        }
        string result = mystack.substr(non_zero_idx);
        
        return result.empty() ? "0" : result;
    }
};