#include <vector>
#include <algorithm>
#include <tuple>

using namespace std;

class Solution {
    struct Element {
        long long weight = 0;
        vector<int> indices;
        bool isBetterThan(const Element& other) const {
            if (weight != other.weight) {
                return weight > other.weight;
            }
            return indices < other.indices; 
        }
    };

public:
    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        int n = intervals.size();
        
        using IntervalTuple = tuple<int, int, int, int>;
        vector<IntervalTuple> sortedIntervals;
        sortedIntervals.reserve(n);
        
        for (int i = 0; i < n; ++i) {
            sortedIntervals.emplace_back(intervals[i][0], intervals[i][1], intervals[i][2], i);
        }
        sort(sortedIntervals.begin(), sortedIntervals.end(), [](const IntervalTuple& a, const IntervalTuple& b) {
            return get<0>(a) < get<0>(b);
        });

        vector<int> startTimes(n);
        for (int i = 0; i < n; ++i) {
            startTimes[i] = get<0>(sortedIntervals[i]);
        }
        vector<vector<Element>> memo(n, vector<Element>(5));
        vector<vector<bool>> visited(n, vector<bool>(5, false));

        auto solve = [&](auto& self, int idx, int quota) -> Element {
            if (idx == n || quota == 0) {
                return Element{0, {}};
            }
            if (visited[idx][quota]) {
                return memo[idx][quota];
            }
            Element bestOption = self(self, idx + 1, quota);
            auto [l, r, weight, origIdx] = sortedIntervals[idx];
            
            int nextIdx = upper_bound(startTimes.begin(), startTimes.end(), r) - startTimes.begin();
            
            Element takeOption = self(self, nextIdx, quota - 1);
            takeOption.weight += weight;
            takeOption.indices.push_back(origIdx);
            
            sort(takeOption.indices.begin(), takeOption.indices.end());

            if (takeOption.isBetterThan(bestOption)) {
                bestOption = takeOption;
            }

            visited[idx][quota] = true;
            return memo[idx][quota] = bestOption;
        };

        Element finalResult = solve(solve, 0, 4);
        return finalResult.indices;
    }
};
