struct Node {
    array<int, 26> children;
    bool isEnd = false;
    Node() { children.fill(-1); }
};
class Trie {
public:
    vector<Node> nodes{1};
    Trie() {}
    void insert(const string& word) {
        int curr = 0;
        for (char c : word) {
            if (this->nodes[curr].children[c - 'a'] == -1) {
                this->nodes[curr].children[c - 'a'] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[c - 'a'];
        }
        this->nodes[curr].isEnd = true;
    }
};
void solve(Trie* t, string& comb, string& answer, int curr) {
    for (int i = 0; i < 26; i++) {
        if (t->nodes[curr].children[i] != -1) {
            if (t->nodes[t->nodes[curr].children[i]].isEnd) {
                comb.push_back(i + 'a');
                solve(t, comb, answer, t->nodes[curr].children[i]);
                comb.pop_back();
            }
        }
    }
    answer = answer.size() == comb.size()  ? answer
             : answer.size() > comb.size() ? answer
                                           : comb;
}
class Solution {
private:
    Trie* t = nullptr;

public:
    Solution() { this->t = new Trie(); }
    string longestWord(vector<string>& words) {
        for (auto& word : words)
            this->t->insert(word);
        int curr = 0;
        string answer;
        string comb;
        solve(t, comb, answer, curr);
        return answer;
    }
    ~Solution() { delete this->t; }
};