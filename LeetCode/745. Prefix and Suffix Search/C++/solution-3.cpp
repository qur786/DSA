class WordFilter {
private:
    struct Node {
        array<int, 27> children;
        int index = -1;
        Node() { children.fill(-1); }
    };
    static int getChildrenIndex(char c) { return c == '#' ? 26 : c - 'a'; }
    vector<Node> nodes{1};
    void insert(const string& s, int idx) {
        int curr = 0;
        for (char c : s) {
            int index = getChildrenIndex(c);
            int next = nodes[curr].children[index];
            if (next == -1) {
                next = nodes.size();
                nodes.emplace_back();
                nodes[curr].children[index] = next;
            }
            curr = next;
            nodes[curr].index = idx;
        }
    }
    int search(const string& pref, const string& suff) {
        string s = suff + "#" + pref;
        int curr = 0;
        for (char c : s) {
            int index = getChildrenIndex(c);
            curr = nodes[curr].children[index];
            if (curr == -1)
                return curr;
        }

        return nodes[curr].index;
    }

public:
    WordFilter(vector<string>& words) {
        int index = 0;
        for (const auto& word : words) {
            string path = word + "#" + word;
            int wordSize = word.size();
            for (int i = 0; i <= wordSize; i++)
                insert(path.substr(i), index);

            index += 1;
        }
    }

    int f(string pref, string suff) { return search(pref, suff); }
};

/**
 * Your WordFilter object will be instantiated and called as such:
 * WordFilter* obj = new WordFilter(words);
 * int param_1 = obj->f(pref,suff);
 */