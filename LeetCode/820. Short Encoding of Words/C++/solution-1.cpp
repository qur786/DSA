class Solution {
private:
    struct Node {
        array<int, 26> children;
        bool end = false;
        string word;
        Node() { children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
            if (nodes[curr].word.size() < s.size())
                nodes[curr].word = s;
        }
        nodes[curr].end = true;
    }
    string search(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            curr = nodes[curr].children[index];
        }

        return nodes[curr].word;
    }

public:
    int minimumLengthEncoding(vector<string>& words) {
        unordered_set<string> encoding;
        for (string& word : words)
            insert(word);
        for (string& word : words)
            encoding.insert(search(word));

        int len = 0;
        for (const string& s : encoding)
            len += s.size() + 1;

        return len;
    }
};