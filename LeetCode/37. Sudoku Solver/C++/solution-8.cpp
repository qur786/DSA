class Solution {
private:
    bool solve(vector<vector<char>>& board, vector<pair<int, int>>& emptyCells,
               int* rows, int* cols, int* box, int n, int index) {
        if (index == emptyCells.size())
            return true;

        auto [x, y] = emptyCells[index];
        int boxCell = 3 * (x / 3) + y / 3;
        int used = rows[x] | cols[y] | box[boxCell];

        for (int i = 1; i <= n; i++) {
            int bit = 1 << i;
            if (used & bit)
                continue;
            rows[x] |= bit;
            cols[y] |= bit;
            box[boxCell] |= bit;
            board[x][y] = i + '0';
            if (solve(board, emptyCells, rows, cols, box, n, index + 1))
                return true;
            rows[x] ^= bit;
            cols[y] ^= bit;
            box[boxCell] ^= bit;
            board[x][y] = '.';
        }

        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        int n = 9;
        int rows[9] = {0}, cols[9] = {0}, box[9] = {0};
        vector<pair<int, int>> emptyCells;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == '.')
                    emptyCells.emplace_back(i, j);
                else {
                    int val = board[i][j] - '0';
                    int bit = 1 << val;
                    int boxCell = 3 * (i / 3) + j / 3;
                    rows[i] |= bit;
                    cols[j] |= bit;
                    box[boxCell] |= bit;
                }
            }
        }

        solve(board, emptyCells, rows, cols, box, n, 0);
    }
};