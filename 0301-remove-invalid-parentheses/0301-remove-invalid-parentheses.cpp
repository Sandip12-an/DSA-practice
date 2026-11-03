#include <string>
#include <vector>
#include <queue>
#include <unordered_set>

class Solution {
private:
    bool isValid(const std::string& str) {
        int count = 0;
        for (char c : str) {
            if (c == '(') {
                count++;
            } else if (c == ')') {
                count--;
                if (count < 0) return false; 
            }
        }
        return count == 0;
    }

public:
    std::vector<std::string> removeInvalidParentheses(std::string s) {
        std::vector<std::string> result;
        if (s.empty()) return {""};

        std::queue<std::string> q;
        std::unordered_set<std::string> visited;

        q.push(s);
        visited.insert(s);

        bool found = false;

        while (!q.empty()) {
            int level_size = q.size();
            for (int i = 0; i < level_size; i++) {
                std::string curr = q.front();
                q.pop();

                if (isValid(curr)) {
                    result.push_back(curr);
                    found = true; 
                }
                if (found) continue;
                for (int j = 0; j < curr.length(); j++) {
                    if (curr[j] != '(' && curr[j] != ')') continue; 

                    std::string next_state = curr.substr(0, j) + curr.substr(j + 1);
                    
                    if (visited.find(next_state) == visited.end()) {
                        q.push(next_state);
                        visited.insert(next_state);
                    }
                }
            }
            if (found) break;
        }

        return result;
    }
};
