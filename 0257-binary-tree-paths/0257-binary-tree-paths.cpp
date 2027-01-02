/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::string> binaryTreePaths(TreeNode* root) {
        std::vector<std::string> result;
        if (root == nullptr) {
            return result;
        }

        std::string path;
        dfs(root, path, result);
        return result;
    }

private:
    void dfs(TreeNode* node, std::string& path,
             std::vector<std::string>& result) {
        std::size_t prevLen = path.size();
        if (!path.empty()) {
            path += "->";
        }
        path += std::to_string(node->val);

        if (node->left == nullptr && node->right == nullptr) {
            result.push_back(path);
        } else {
            if (node->left != nullptr) {
                dfs(node->left, path, result);
            }
            if (node->right != nullptr) {
                dfs(node->right, path, result);
            }
        }

        path.resize(prevLen);
    }
};
