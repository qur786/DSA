class Trie {
public:
    vector<Trie*> nodes{26, nullptr};
    bool isEnd = false;
    void setEnd(bool val) { this->isEnd = val; }
    void insert(const string& word) {
        auto curr = this;
        for (char c : word) {
            if (!curr->nodes[c - 'a']) {
                curr->nodes[c - 'a'] = new Trie();
            }
            curr = curr->nodes[c - 'a'];
        }
        curr->setEnd(true);
    }
    ~Trie() {
        for (auto child : nodes)
            delete child;
    }
};
class Solution {
private:
    Trie* root = nullptr;
    void solve(Trie* node, string& temp, string& answer) {
        for (int i = 0; i < 26; i++) {
            auto child = node->nodes[i];
            if (child && child->isEnd) {
                temp.push_back(i + 'a');
                solve(child, temp, answer);
                temp.pop_back();
            }
        }

        if (answer.size() < temp.size() ||
            answer.size() == temp.size() && temp < answer)
            answer = temp;
    }

public:
    Solution() { root = new Trie(); }
    string longestWord(vector<string>& words) {
        string answer, temp;
        for (auto& word : words) {
            this->root->insert(word);
        }
        solve(root, temp, answer);

        return answer;
    }
    ~Solution() { delete root; }
};