class Solution {
private:
    struct Node {
        array<int, 27> next;
        string word;
        Node() { next.fill(-1); }
    };
    static int getIndex(char c) { return c == '#' ? 26 : c - 'a'; }
    vector<Node> nodes{1};
    void insert(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = getIndex(s[i]);
            if (nodes[curr].next[index] == -1) {
                nodes[curr].next[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[index];
            if (nodes[curr].word.size() < s.size())
                nodes[curr].word = s;
        }
    }
    string search(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = getIndex(s[i]);
            curr = nodes[curr].next[index];
        }
        return nodes[curr].word;
    }

public:
    int minimumLengthEncoding(vector<string>& words) {
        int len = 0;
        unordered_set<string> encoding;
        for (string& s : words)
            insert(s);
        for (string& s : words) {
            string found = search(s);
            if (encoding.insert(found).second)
                len += 1 + found.size();
        }

        return len;
    }
};