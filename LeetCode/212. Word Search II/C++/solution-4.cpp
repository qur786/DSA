class Solution {
    struct Node {
        array<int, 26> children;
        int end = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    static constexpr int rowD[4] = {0, 0, 1, -1};
    static constexpr int colD[4] = {1, -1, 0, 0};
    void insert(string& s) {
        int curr = 0;
        for (char c : s) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
        }
        nodes[curr].end += 1;
    }
    void solve(vector<vector<char>>& board, vector<string>& answer,
               string& comb, int curr, int x, int y, int rows, int cols) {
        if (nodes[curr].end-- > 0)
            answer.push_back(comb);
        for (int d = 0; d < 4; d++) {
            int adjX = x + rowD[d];
            int adjY = y + colD[d];

            if (0 <= adjX && adjX < rows && 0 <= adjY && adjY < cols &&
                board[adjX][adjY] != '#') {
                int index = board[adjX][adjY] - 'a';
                int newCurr = nodes[curr].children[index];
                if (newCurr != -1) {
                    char c = board[adjX][adjY];
                    comb.push_back(c);
                    board[adjX][adjY] = '#';
                    solve(board, answer, comb, newCurr, adjX, adjY, rows, cols);
                    board[adjX][adjY] = c;
                    comb.pop_back();
                }
            }
        }
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {
        for (string& word : words)
            insert(word);
        int rows = board.size(), cols = board[0].size();
        int curr = 0;
        string comb;
        vector<string> answer;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int c = board[i][j];
                int index = c - 'a';
                if (nodes[curr].children[index] != -1) {
                    comb.push_back(c);
                    board[i][j] = '#';
                    solve(board, answer, comb, nodes[curr].children[index], i,
                          j, rows, cols);
                    comb.pop_back();
                    board[i][j] = c;
                }
            }
        }

        return answer;
    }
};