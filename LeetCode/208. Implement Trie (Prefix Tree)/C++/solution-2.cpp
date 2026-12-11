class Node {
public:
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
            if (nodes[curr].children[c - 'a'] == -1) {
                nodes[curr].children[c - 'a'] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[c - 'a'];
        }
        nodes[curr].isEnd = true;
    }

    bool search(string word) {
        int curr = 0;
        for (char c : word) {
            if (nodes[curr].children[c - 'a'] == -1)
                return false;
            curr = nodes[curr].children[c - 'a'];
        }
        return nodes[curr].isEnd;
    }

    bool startsWith(string prefix) {
        int curr = 0;
        for (char c : prefix) {
            if (nodes[curr].children[c - 'a'] == -1)
                return false;
            curr = nodes[curr].children[c - 'a'];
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