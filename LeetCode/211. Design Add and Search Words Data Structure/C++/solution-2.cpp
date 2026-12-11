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
    void insert(string& word) {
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
    bool search(string& word, int index, int curr) {
        for (int i = index; i < word.size(); i++) {
            if (word[i] == '.') {
                for (int j = 0; j < 26; j++) {
                    if (nodes[curr].children[j] != -1)
                        if (search(word, i + 1, nodes[curr].children[j]))
                            return true;
                }
                return false;
            } else if (nodes[curr].children[word[i] - 'a'] != -1) {
                curr = nodes[curr].children[word[i] - 'a'];
            } else
                return false;
        }
        return nodes[curr].isEnd;
    }
};
class WordDictionary {
private:
    Trie* t = nullptr;

public:
    WordDictionary() { t = new Trie(); }

    void addWord(string word) { t->insert(word); }

    bool search(string word) { return t->search(word, 0, 0); }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */