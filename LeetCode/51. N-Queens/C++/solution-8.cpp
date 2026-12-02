class Solution {
private:
    void solve(vector<string>& chess, vector<vector<string>>& answer,
               vector<bool>& cols, vector<bool>& dig, vector<bool>& andig,
               int n, int row) {
        if (n == row) {
            answer.push_back(chess);
            return;
        }

        for (int i = 0; i < n; i++) {
            if (cols[i] || dig[row - i + n] || andig[row + i])
                continue;
            cols[i] = dig[row - i + n] = andig[row + i] = true;
            chess[row][i] = 'Q';
            solve(chess, answer, cols, dig, andig, n, row + 1);
            chess[row][i] = '.';
            cols[i] = dig[row - i + n] = andig[row + i] = false;
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<bool> cols(n, false), dig(2 * n, false), andig(2 * n, false);
        vector<string> chess(n, string(n, '.'));
        int row = 0;
        vector<vector<string>> answer;
        solve(chess, answer, cols, dig, andig, n, row);

        return answer;
    }
};