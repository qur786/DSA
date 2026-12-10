class Node {
public:
    vector<Node*> children{26, nullptr};
    bool isEnd = false;
    void insert(const string& s) {
        int size = s.size();
        Node* curr = this;
        for (int i = 0; i < size; i++) {
            if (!curr->children[s[i] - 'a']) {
                curr->children[s[i] - 'a'] = new Node();
            }
            curr = curr->children[s[i] - 'a'];
        }
        curr->isEnd = true;
    }
    bool walk(const string& s, int index, Node* root) {
        int size = s.size();
        Node* curr = root;
        for (int i = index; i < size; i++) {
            if (s[i] == '.') {
                for (auto node : curr->children)
                    if (node)
                        if (this->walk(s, i + 1, node))
                            return true;
                return false;
            }
            if (!curr->children[s[i] - 'a'])
                return false;
            curr = curr->children[s[i] - 'a'];
        }
        if (curr->isEnd)
            return true;
        return false;
    }
    ~Node() {
        for (auto child : children) {
            delete child;
        }
    }
};
class WordDictionary {
private:
    Node* root = nullptr;

public:
    WordDictionary() { root = new Node(); }

    void addWord(string word) { root->insert(word); }

    bool search(string word) { return root->walk(word, 0, root); }

    ~WordDictionary() { delete root; }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */