struct Node {
    array<int, 26> children;
    bool isEnd = false;
    Node() { this->children.fill(-1); }
};
class WordDictionary {
private:
    vector<Node> nodes{1};

public:
    WordDictionary() {}

    void addWord(string word) {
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

    bool search(string word, int index = 0, int curr = 0) {
        if (index == word.size())
            return this->nodes[curr].isEnd;

        for (int i = index; i < word.size(); i++) {
            char c = word[i];
            if (c == '.') {
                for (int j = 0; j < 26; j++)
                    if (this->nodes[curr].children[j] != -1)
                        if (search(word, i + 1, this->nodes[curr].children[j]))
                            return true;

                return false;
            } else if (this->nodes[curr].children[c - 'a'] == -1)
                return false;
            curr = this->nodes[curr].children[c - 'a'];
        }
        return this->nodes[curr].isEnd;
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */