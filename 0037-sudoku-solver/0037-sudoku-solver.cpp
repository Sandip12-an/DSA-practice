#include <array>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    void solveSudoku(vector<vector<char>>& board) {
        rows.fill(0);
        cols.fill(0);
        boxes.fill(0);
        empties.clear();

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') {
                    empties.push_back({r, c});
                } else {
                    int bit = 1 << (board[r][c] - '1');
                    int b = (r / 3) * 3 + (c / 3);
                    rows[r] |= bit;
                    cols[c] |= bit;
                    boxes[b] |= bit;
                }
            }
        }

        dfs(0, board);
    }

private:
    static constexpr int ALL_DIGITS = (1 << 9) - 1;
    array<int, 9> rows{};
    array<int, 9> cols{};
    array<int, 9> boxes{};
    vector<pair<int, int>> empties;

    bool dfs(int idx, vector<vector<char>>& board) {
        if (idx == static_cast<int>(empties.size())) {
            return true;
        }

        // MRV: swap the most constrained remaining cell into empties[idx]
        int bestPos = idx;
        int bestMask = 0;
        int bestCount = 10;

        for (int i = idx; i < static_cast<int>(empties.size()); ++i) {
            auto [r, c] = empties[i];
            int b = (r / 3) * 3 + (c / 3);
            int mask = ALL_DIGITS & ~(rows[r] | cols[c] | boxes[b]);
            int cnt = __builtin_popcount(mask);

            if (cnt == 0) {
                return false; 
            }
            if (cnt < bestCount) {
                bestCount = cnt;
                bestMask = mask;
                bestPos = i;
                if (cnt == 1) {
                    break; 
                }
            }
        }

        swap(empties[idx], empties[bestPos]);
        auto [r, c] = empties[idx];
        int b = (r / 3) * 3 + (c / 3);

        int candidates = bestMask;
        while (candidates != 0) {
            int bit = candidates & -candidates;
            candidates ^= bit;
            int digitIdx = __builtin_ctz(bit); 

            board[r][c] = static_cast<char>('1' + digitIdx);
            rows[r] ^= bit;
            cols[c] ^= bit;
            boxes[b] ^= bit;

            if (dfs(idx + 1, board)) {
                return true;
            }

            board[r][c] = '.';
            rows[r] ^= bit;
            cols[c] ^= bit;
            boxes[b] ^= bit;
        }

        swap(empties[idx], empties[bestPos]);
        return false;
    }
};
