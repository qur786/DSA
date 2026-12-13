struct Node {
    array<int, 26> children;
    bool isEnd = false;
    Node() { children.fill(-1); }
};
class Trie {
private:
    vector<Node> nodes{1};
public:
    Trie() {}

    void insert(string word) {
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

    bool search(string word) {
        int curr = 0;
        for (char c : word) {
            if (this->nodes[curr].children[c - 'a'] == -1)
                return false;

            curr = this->nodes[curr].children[c - 'a'];
        }
        return this->nodes[curr].isEnd;
    }

    bool startsWith(string prefix) {
        int curr = 0;
        for (char c : prefix) {
            if (this->nodes[curr].children[c - 'a'] == -1)
                return false;

            curr = this->nodes[curr].children[c - 'a'];
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */