#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> result;
        vector<int> path;
        path.reserve(candidates.size());

        dfs(0, target, candidates, path, result);
        return result;
    }

private:
    void dfs(int start, int remaining, const vector<int>& candidates,
             vector<int>& path, vector<vector<int>>& result) {
        if (remaining == 0) {
            result.push_back(path);
            return;
        }

        for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
            if (i > start && candidates[i] == candidates[i - 1]) {
                continue;
            }
            if (candidates[i] > remaining) {
                break;
            }

            path.push_back(candidates[i]);
            dfs(i + 1, remaining - candidates[i], candidates, path, result);
            path.pop_back();
        }
    }
};
