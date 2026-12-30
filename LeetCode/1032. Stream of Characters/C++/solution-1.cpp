class StreamChecker {
private:
    string letters;
    struct Node {
        array<int, 26> children;
        bool end = false;
        Node() { children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(const string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            int next = nodes[curr].children[index];
            if (next == -1) {
                next = nodes.size();
                nodes.emplace_back();
                nodes[curr].children[index] = next;
            }
            curr = next;
        }
        nodes[curr].end = true;
    }
    bool search(const string& s) const {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            curr = nodes[curr].children[index];
            if (curr == -1)
                break;
            if (nodes[curr].end)
                return true;
        }

        return false;
    }

public:
    StreamChecker(vector<string>& words) {
        for (const auto& word : words)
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