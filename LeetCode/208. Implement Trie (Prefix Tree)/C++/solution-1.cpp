class Node {
public:
    vector<Node*> children{26, nullptr};
    bool isEnd = false;
    Node() {}
    void destruct(Node* child) {
        if (child) {
            for (auto ch : child->children) {
                destruct(ch);
            }
            delete child;
        }
    }
    ~Node() {
        for (auto child : children) {
            this->destruct(child);
        }
    }
};
class Trie {
private:
    Node* root = nullptr;

public:
    Trie() { this->root = new Node(); }

    void insert(string word) {
        Node* curr = root;
        for (auto c : word) {
            if (!curr->children[c - 'a']) {
                curr->children[c - 'a'] = new Node();
            }
            curr = curr->children[c - 'a'];
        }
        curr->isEnd = true;
    }

    bool search(string word) {
        Node* curr = root;
        for (auto c : word) {
            if (!curr->children[c - 'a'])
                return false;
            curr = curr->children[c - 'a'];
        }
        return curr->isEnd;
    }

    bool startsWith(string prefix) {
        Node* curr = root;
        for (auto c : prefix) {
            if (!curr->children[c - 'a'])
                return false;
            curr = curr->children[c - 'a'];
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