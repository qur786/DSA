class Trie {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};

public:
    Trie() {}

    void insert(string word) {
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

    bool search(string word) {
        int curr = 0;
        for (char c : word) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1)
                return false;
            curr = this->nodes[curr].children[index];
        }
        return this->nodes[curr].isEnd;
    }

    bool startsWith(string prefix) {
        int curr = 0;
        for (char c : prefix) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1)
                return false;
            curr = this->nodes[curr].children[index];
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