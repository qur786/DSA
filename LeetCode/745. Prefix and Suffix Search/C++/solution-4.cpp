class WordFilter {
private:
    struct Node {
        array<int, 27> next;
        int word;
        Node() { next.fill(-1); }
    };
    vector<Node> nodes{1};
    static int getIndex(char c) { return c == '#' ? 26 : c - 'a'; }
    void insert(const string& s, int idx) {
        int curr = 0;
        for (char c : s) {
            int index = getIndex(c);
            if (nodes[curr].next[index] == -1) {
                nodes[curr].next[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[index];
            nodes[curr].word = idx;
        }
    }
    int search(const string& s) {
        int curr = 0;
        for (char c : s) {
            int index = getIndex(c);
            if (nodes[curr].next[index] == -1)
                return -1;
            curr = nodes[curr].next[index];
        }
        return nodes[curr].word;
    }

public:
    WordFilter(vector<string>& words) {
        int index = 0;
        for (string& word : words) {
            string path = word + "#" + word;
            for (int i = 0; i <= word.size(); i++) {
                insert(path.substr(i), index);
            }
            index += 1;
        }
    }

    int f(string pref, string suff) { return search(suff + "#" + pref); }
};

/**
 * Your WordFilter object will be instantiated and called as such:
 * WordFilter* obj = new WordFilter(words);
 * int param_1 = obj->f(pref,suff);
 */