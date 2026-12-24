class Solution {
public:
    string decodeString(string s) {
        stack<int> countStack;
        stack<string> strStack;
        string currStr;
        int currNum = 0;

        for (char c : s) {
            if (isdigit(static_cast<unsigned char>(c))) {
                currNum = currNum * 10 + (c - '0');
            } else if (c == '[') {
                countStack.push(currNum);
                strStack.push(move(currStr));
                currNum = 0;
                currStr.clear();
            } else if (c == ']') {
                int repeat = countStack.top();
                countStack.pop();
                string decoded = move(strStack.top());
                strStack.pop();

                decoded.reserve(decoded.size() + currStr.size() * repeat);
                for (int i = 0; i < repeat; ++i) {
                    decoded += currStr;
                }
                currStr = move(decoded);
            } else {
                currStr.push_back(c);
            }
        }

        return currStr;
    }
};
