class WordFilter {
private:
    struct Node {
        array<int, 26> children;
        set<int, greater<>> words;
        Node() { children.fill(-1); }
    };
    vector<string> words;
    vector<Node> nodes{1};
    void insert(const string& s, int index) {
        int curr = 0;
        for (char c : s) {
            int idc = c - 'a';
            int next = nodes[curr].children[idc];

            if (next == -1) {
                next = nodes.size();
                nodes.emplace_back();
                nodes[curr].children[idc] = next;
            }
            curr = next;
            nodes[curr].words.insert(index);
        }
    }

public:
    WordFilter(vector<string>& words) {
        this->words = words;
        for (int i = 0; i < words.size(); i++)
            insert(words[i], i);
    }

    int f(string pref, string suff) {
        int curr = 0;
        for (char c : pref) {
            int index = c - 'a';
            int next = nodes[curr].children[index];

            if (next == -1)
                return -1;
            curr = next;
        }

        const auto& wordIndices = nodes[curr].words;
        for (int idx : wordIndices) {
            const string& word = words[idx];
            if (word.size() < suff.size())
                continue;
            if (word.compare(word.size() - suff.size(), word.size(), suff, 0,
                             suff.size()) == 0)
                return idx;
        }

        return -1;
    }
};

/**
 * Your WordFilter object will be instantiated and called as such:
 * WordFilter* obj = new WordFilter(words);
 * int param_1 = obj->f(pref,suff);
 */