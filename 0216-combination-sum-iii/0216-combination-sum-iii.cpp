#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> result;
        int minSum = k * (k + 1) / 2;
        int maxSum = k * (19 - k) / 2;
        if (k > 9 || n < minSum || n > maxSum) {
            return result;
        }

        vector<int> path;
        path.reserve(k);
        dfs(1, k, n, path, result);
        return result;
    }

private:
    void dfs(int start, int need, int remaining, vector<int>& path,
             vector<vector<int>>& result) {
        if (need == 0) {
            if (remaining == 0) {
                result.push_back(path);
            }
            return;
        }

        int maxDigit = 9 - need + 1;
        for (int d = start; d <= maxDigit; ++d) {
            if (d > remaining) {
                break;
            }

            path.push_back(d);
            dfs(d + 1, need - 1, remaining - d, path, result);
            path.pop_back();
        }
    }
};
