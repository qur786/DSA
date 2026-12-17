class WordDictionary {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};

public:
    WordDictionary() {}

    void addWord(string word) {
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

    bool search(const string& word, int index = 0, int curr = 0) {
        if (index == word.size())
            return this->nodes[curr].isEnd;
        char c = word[index];
        if (c == '.') {
            for (int i = 0; i < 26; i++) {
                if (this->nodes[curr].children[i] != -1)
                    if (search(word, index + 1, this->nodes[curr].children[i]))
                        return true;
            }
            return false;
        } else if (this->nodes[curr].children[c - 'a'] == -1)
            return false;

        return search(word, index + 1, this->nodes[curr].children[c - 'a']);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */