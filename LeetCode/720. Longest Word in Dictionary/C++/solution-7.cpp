class Solution {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& word) {
        int curr = 0;
        for (char c : word) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
        }
        this->nodes[curr].isEnd = true;
    }
    void solve(string& comb, string& answer, int curr) {
        for (int i = 0; i < 26; i++) {
            if (this->nodes[curr].children[i] == -1)
                continue;
            int newCurr = this->nodes[curr].children[i];
            if (!this->nodes[newCurr].isEnd)
                continue;
            comb.push_back(i + 'a');
            if (answer.size() < comb.size())
                answer = comb;
            solve(comb, answer, newCurr);
            comb.pop_back();
        }
    }

public:
    string longestWord(vector<string>& words) {
        for (auto& word : words)
            this->insert(word);
        string comb, answer;
        solve(comb, answer, 0);

        return answer;
    }
};