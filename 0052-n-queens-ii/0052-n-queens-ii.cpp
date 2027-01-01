class Solution {
public:
    int totalNQueens(int n) {
        int allCols = (1 << n) - 1;
        return dfs(allCols, 0, 0, 0);
    }

private:
    int dfs(int allCols, int cols, int diag1, int diag2) {
        if (cols == allCols) {
            return 1;
        }

        int count = 0;
        int available = allCols & ~(cols | diag1 | diag2);

        while (available != 0) {
            int bit = available & -available; 
            available ^= bit;               

            count += dfs(
                allCols,
                cols | bit,
                (diag1 | bit) << 1,
                (diag2 | bit) >> 1
            );
        }

        return count;
    }
};
