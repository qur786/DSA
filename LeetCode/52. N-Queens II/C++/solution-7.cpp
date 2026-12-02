class Solution {
private:
    void solve(int& answer, vector<bool>& cols, vector<bool>& dig,
               vector<bool>& andig, int n, int row) {
        if (n == row) {
            answer += 1;
            return;
        }

        for (int i = 0; i < n; i++) {
            if (cols[i] || dig[row - i + n] || andig[row + i])
                continue;
            cols[i] = dig[row - i + n] = andig[row + i] = true;
            solve(answer, cols, dig, andig, n, row + 1);
            cols[i] = dig[row - i + n] = andig[row + i] = false;
        }
    }

public:
    int totalNQueens(int n) {
        vector<bool> cols(n, false), dig(2 * n, false), andig(2 * n, false);
        int row = 0;
        int answer = 0;
        solve(answer, cols, dig, andig, n, row);

        return answer;
    }
};