class Solution {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        bool passed = false;
        Node() { this->children.fill(-1); }
    };
    static constexpr int rowD[4] = {0, 0, 1, -1};
    static constexpr int colD[4] = {1, -1, 0, 0};
    vector<Node> nodes{1};
    void insert(const string& s) {
        int curr = 0;
        for (char c : s) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
        }
        this->nodes[curr].isEnd = true;
    }
    void solve(vector<vector<char>>& board, int curr, int x, int y, int rows,
               int cols, string& comb, vector<string>& answer) {

        if (this->nodes[curr].isEnd && !this->nodes[curr].passed) {
            answer.push_back(comb);
            this->nodes[curr].passed = true;
        }

        for (int d = 0; d < 4; d++) {
            int adjX = x + rowD[d];
            int adjY = y + colD[d];

            if (0 <= adjX && adjX < rows && 0 <= adjY && adjY < cols &&
                board[adjX][adjY] != '#' &&
                this->nodes[curr].children[board[adjX][adjY] - 'a'] != -1) {
                char c = board[adjX][adjY];
                comb.push_back(c);
                board[adjX][adjY] = '#';
                solve(board, this->nodes[curr].children[c - 'a'], adjX, adjY,
                      rows, cols, comb, answer);
                board[adjX][adjY] = c;
                comb.pop_back();
            }
        }
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {
        for (const auto& word : words)
            this->insert(word);
        vector<string> answer;
        int rows = board.size(), cols = board[0].size();

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                char c = board[i][j];
                int index = c - 'a';
                if (this->nodes[0].children[index] != -1) {
                    string comb;
                    comb.push_back(c);
                    board[i][j] = '#';
                    solve(board, this->nodes[0].children[index], i, j, rows,
                          cols, comb, answer);
                    board[i][j] = c;
                }
            }
        }

        return answer;
    }
};