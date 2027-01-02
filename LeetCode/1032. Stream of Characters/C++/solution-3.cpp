class StreamChecker {
private:
    struct Node {
        array<int, 26> next;
        bool end = false;
        Node() { next.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& s) {
        int size = s.size();
        int curr = 0;
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            if (nodes[curr].next[index] == -1) {
                nodes[curr].next[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[index];
        }
        nodes[curr].end = true;
    }
    bool search(string& s) {
        int size = s.size();
        int curr = 0;
        for (int i = size - 1; i >= 0 && curr != -1; i--) {
            int index = s[i] - 'a';
            curr = nodes[curr].next[index];
            if (curr != -1 && nodes[curr].end)
                return true;
        }
        return false;
    }
    string letters;

public:
    StreamChecker(vector<string>& words) {
        for (auto& word : words)
            insert(word);
    }

    bool query(char letter) {
        letters.push_back(letter);
        return search(letters);
    }
};

/**
 * Your StreamChecker object will be instantiated and called as such:
 * StreamChecker* obj = new StreamChecker(words);
 * bool param_1 = obj->query(letter);
 */