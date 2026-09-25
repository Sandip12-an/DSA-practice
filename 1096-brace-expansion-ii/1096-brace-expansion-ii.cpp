#include <vector>
#include <string>
#include <set>
#include <stack>
#include <algorithm>

class Solution {
private:
    // Helper function to perform cross-multiplication (cartesian product) of two string sets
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
        // Stack holds the list of separated group sets for each nested layer
        std::stack<std::vector<std::set<std::string>>> layers;
        
        // Push the base layer initialized with a single set containing an empty string
        layers.push({{""}});

        for (int i = 0; i < expression.length(); ++i) {
            char ch = expression[i];

            if (ch == '{') {
                // Enter a new nested layer
                layers.push({{""}});
            } 
            else if (ch == '}') {
                // Exit the current layer and evaluate its groups
                auto currentGroups = layers.top();
                layers.pop();
                
                // Union operation: Merge all comma-separated groups at this level
                std::set<std::string> unifiedLayer;
                for (const auto& group : currentGroups) {
                    unifiedLayer.insert(group.begin(), group.end());
                }

                // Concatenate the resolved layer with the last active group of the parent layer
                auto& parentGroups = layers.top();
                parentGroups.back() = mergeProduct(parentGroups.back(), unifiedLayer);
            } 
            else if (ch == ',') {
                // Create a new group under the current layer for the next union operand
                layers.top().push_back({""});
            } 
            else {
                // Read consecutive letters as a single word
                std::string word = "";
                while (i < expression.length() && std::isalpha(expression[i])) {
                    word += expression[i];
                    i++;
                }
                i--; // Step back to correct loop overshoot
                
                // Concatenate this word with the current active group
                auto& currentGroups = layers.top();
                currentGroups.back() = mergeProduct(currentGroups.back(), {word});
            }
        }

        // Final step: Union all groups at the base layer
        std::set<std::string> finalResult;
        for (const auto& group : layers.top()) {
            finalResult.insert(group.begin(), group.end());
        }

        // Return sorted elements (std::set natively maintains alphabetical order)
        return std::vector<std::string>(finalResult.begin(), finalResult.end());
    }
};
