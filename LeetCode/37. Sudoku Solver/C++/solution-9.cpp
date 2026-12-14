class Solution {
private:
    bool solve(vector<vector<char>>& board, int rows, int cols, int* row,
               int* col, int* box, vector<pair<int, int>>& emptyCells,
               int index) {
        if (index == emptyCells.size())
            return true;

        auto [x, y] = emptyCells[index];
        int boxCell = 3 * (x / 3) + y / 3;
        int used = row[x] | col[y] | box[boxCell];

        for (int i = 0; i < 9; i++) {
            int bit = 1 << (i + 1);
            if (used & bit)
                continue;
            row[x] |= bit;
            col[y] |= bit;
            box[boxCell] |= bit;
            board[x][y] = i + '1';
            if (solve(board, rows, cols, row, col, box, emptyCells, index + 1))
                return true;
            row[x] ^= bit;
            col[y] ^= bit;
            box[boxCell] ^= bit;
            board[x][y] = '.';
        }
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        int rows = board.size(), cols = board[0].size();
        int row[9] = {0}, col[9] = {0}, box[9] = {0};
        vector<pair<int, int>> emptyCells;
        int index = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == '.')
                    emptyCells.emplace_back(i, j);
                else {
                    int bit = 1 << (board[i][j] - '0');
                    row[i] |= bit;
                    col[j] |= bit;
                    int boxCell = 3 * (i / 3) + j / 3;
                    box[boxCell] |= bit;
                }
            }
        }

        solve(board, rows, cols, row, col, box, emptyCells, index);
    }
};