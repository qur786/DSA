class Solution {
private:
    struct Node {
        array<int, 26> children;
        string word;
        int remaining = 0;
        Node() { this->children.fill(-1); }
    };
    static constexpr int rowD[4] = {0, 0, 1, -1};
    static constexpr int colD[4] = {1, -1, 0, 0};
    vector<Node> nodes;
    void insert(const string& s) {
        int curr = 0;
        for (char c : s) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
            this->nodes[curr].remaining += 1;
        }
        this->nodes[curr].word = s;
    }
    void solve(vector<vector<char>>& board, int curr, int x, int y, int rows,
               int cols, vector<int>& path, vector<string>& answer) {
        if (!this->nodes[curr].word.empty()) {
            answer.push_back(std::move(this->nodes[curr].word));
            for (int nodeIndex : path)
                this->nodes[nodeIndex].remaining -= 1;
        }

        if (this->nodes[curr].remaining == 0)
            return;

        for (int d = 0; d < 4; d++) {
            int adjX = x + rowD[d];
            int adjY = y + colD[d];

            if (0 <= adjX && adjX < rows && 0 <= adjY && adjY < cols &&
                board[adjX][adjY] != '#' &&
                this->nodes[curr].children[board[adjX][adjY] - 'a'] != -1) {
                char c = board[adjX][adjY];
                board[adjX][adjY] = '#';
                path.push_back(this->nodes[curr].children[c - 'a']);
                solve(board, this->nodes[curr].children[c - 'a'], adjX, adjY,
                      rows, cols, path, answer);
                board[adjX][adjY] = c;
                path.pop_back();
            }
        }
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {
        if (board.empty() || board[0].empty())
            return {};
        nodes.clear();
        nodes.emplace_back();
        for (const auto& word : words)
            this->insert(word);
        vector<string> answer;
        int rows = board.size(), cols = board[0].size();

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                char c = board[i][j];
                int index = c - 'a';
                if (this->nodes[0].children[index] != -1) {
                    vector<int> path;
                    board[i][j] = '#';
                    path.push_back(this->nodes[0].children[index]);
                    solve(board, this->nodes[0].children[index], i, j, rows,
                          cols, path, answer);
                    board[i][j] = c;
                }
            }
        }

        return answer;
    }
};