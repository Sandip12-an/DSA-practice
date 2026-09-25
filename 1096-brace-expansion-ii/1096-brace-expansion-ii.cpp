#include <vector>
#include <string>
#include <set>
#include <stack>
#include <algorithm>

class Solution {
private:
    std::set<std::string> mergeProduct(const std::set<std::string>& set1, const std::set<std::string>& set2) {
        std::set<std::string> result;
        for (const auto& str1 : set1) {
            for (const auto& str2 : set2) {
                result.insert(str1 + str2);
            }
        }
        return result;
    }

public:
    std::vector<std::string> braceExpansionII(std::string expression) {
        std::stack<std::vector<std::set<std::string>>> layers;
        layers.push({{""}});

        for (int i = 0; i < expression.length(); ++i) {
            char ch = expression[i];

            if (ch == '{') {
                layers.push({{""}});
            } 
            else if (ch == '}') {
                auto currentGroups = layers.top();
                layers.pop();
                std::set<std::string> unifiedLayer;
                for (const auto& group : currentGroups) {
                    unifiedLayer.insert(group.begin(), group.end());
                }

                auto& parentGroups = layers.top();
                parentGroups.back() = mergeProduct(parentGroups.back(), unifiedLayer);
            } 
            else if (ch == ',') {
                layers.top().push_back({""});
            } 
            else {
                std::string word = "";
                while (i < expression.length() && std::isalpha(expression[i])) {
                    word += expression[i];
                    i++;
                }
                i--; 
                auto& currentGroups = layers.top();
                currentGroups.back() = mergeProduct(currentGroups.back(), {word});
            }
        }

        std::set<std::string> finalResult;
        for (const auto& group : layers.top()) {
            finalResult.insert(group.begin(), group.end());
        }
        return std::vector<std::string>(finalResult.begin(), finalResult.end());
    }
};
