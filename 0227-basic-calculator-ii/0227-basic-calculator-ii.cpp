class Solution {
public:
    int calculate(string s) {
        long long result = 0;
        long long lastNum = 0;
        long long num = 0;
        char op = '+';
        int n = static_cast<int>(s.size());

        for (int i = 0; i < n; ++i) {
            char c = s[i];
            if (isdigit(static_cast<unsigned char>(c))) {
                num = num * 10 + (c - '0');
            }

            bool isOperator = (c == '+' || c == '-' || c == '*' || c == '/');
            if (isOperator || i == n - 1) {
                if (op == '+') {
                    result += lastNum;
                    lastNum = num;
                } else if (op == '-') {
                    result += lastNum;
                    lastNum = -num;
                } else if (op == '*') {
                    lastNum *= num;
                } else if (op == '/') {
                    lastNum /= num;
                }
                op = c;
                num = 0;
            }
        }

        return static_cast<int>(result + lastNum);
    }
};
