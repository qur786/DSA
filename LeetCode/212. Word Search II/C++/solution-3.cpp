class Solution {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        int count = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& word) {
        int curr = 0;
        for (char c : word) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
            nodes[curr].count += 1;
        }
        nodes[curr].isEnd = true;
    }
    static constexpr int rowD[4] = {0, 0, 1, -1};
    static constexpr int colD[4] = {1, -1, 0, 0};
    void search(vector<vector<char>>& board, int curr, int x, int y, int rows,
                int cols, string& comb, vector<string>& answer,
                vector<int>& path) {
        if (nodes[curr].isEnd) {
            nodes[curr].isEnd = false;
            answer.push_back(comb);
            for (int nodeIndex : path)
                nodes[nodeIndex].count -= 1;
        }
        if (nodes[curr].count == 0)
            return;
        for (int d = 0; d < 4; d++) {
            int adjX = x + rowD[d];
            int adjY = y + colD[d];

            if (0 <= adjX && adjX < rows && 0 <= adjY && adjY < cols &&
                board[adjX][adjY] != '#') {
                char c = board[adjX][adjY];
                int index = c - 'a';
                int newCurr = nodes[curr].children[index];
                if (newCurr == -1)
                    continue;
                board[adjX][adjY] = '#';
                comb.push_back(c);
                path.push_back(newCurr);
                search(board, newCurr, adjX, adjY, rows, cols, comb, answer,
                       path);
                comb.pop_back();
                board[adjX][adjY] = c;
                path.pop_back();
            }
        }
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {
        for (auto& word : words)
            insert(word);
        int rows = board.size(), cols = board[0].size();
        string comb;
        vector<string> answer;
        int curr = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                char c = board[i][j];
                int index = c - 'a';
                if (nodes[curr].children[index] != -1) {
                    vector<int> path;
                    int newCurr = nodes[curr].children[index];
                    comb.push_back(c);
                    board[i][j] = '#';
                    path.push_back(newCurr);
                    search(board, newCurr, i, j, rows, cols, comb, answer,
                           path);
                    comb.pop_back();
                    board[i][j] = c;
                }
            }
        }

        return answer;
    }
};