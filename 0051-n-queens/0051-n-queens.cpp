#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> results;
        vector<string> board(n, string(n, '.'));
        vector<bool> cols(n, false);
        vector<bool> antiDiag(2 * n - 1, false); // row + col
        vector<bool> mainDiag(2 * n - 1, false); // row - col + n - 1

        backtrack(0, n, board, cols, antiDiag, mainDiag, results);
        return results;
    }

private:
    void backtrack(
        int row,
        int n,
        vector<string>& board,
        vector<bool>& cols,
        vector<bool>& antiDiag,
        vector<bool>& mainDiag,
        vector<vector<string>>& results
    ) {
        if (row == n) {
            results.push_back(board);
            return;
        }

        for (int col = 0; col < n; ++col) {
            int ad = row + col;
            int md = row - col + n - 1;
            if (cols[col] || antiDiag[ad] || mainDiag[md]) {
                continue;
            }

            board[row][col] = 'Q';
            cols[col] = antiDiag[ad] = mainDiag[md] = true;

            backtrack(row + 1, n, board, cols, antiDiag, mainDiag, results);

            board[row][col] = '.';
            cols[col] = antiDiag[ad] = mainDiag[md] = false;
        }
    }
};
