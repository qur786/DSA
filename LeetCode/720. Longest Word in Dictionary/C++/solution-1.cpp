class Solution {
private:
    class Node {
    public:
        array<int, 26> children;
        bool isEnd = false;
        Node() { children.fill(-1); }
    };
    void insert(string& s, vector<Node>& nodes) {
        int curr = 0;
        for (char c : s) {
            if (nodes[curr].children[c - 'a'] == -1) {
                nodes.emplace_back();
                nodes[curr].children[c - 'a'] = nodes.size() - 1;
            }
            curr = nodes[curr].children[c - 'a'];
        }
        nodes[curr].isEnd = true;
    }
    void solve(vector<Node>& nodes, string& maxStr, string& currStr, int curr) {
        int size = 26;
        for (int i = 0; i < 26; i++) {
            int index = nodes[curr].children[i];
            if (index == -1 || !nodes[index].isEnd)
                continue;

            currStr.push_back(i + 'a');
            if (currStr.size() > maxStr.size())
                maxStr = currStr;
            solve(nodes, maxStr, currStr, index);
            currStr.pop_back();
        }
    }

public:
    string longestWord(vector<string>& words) {
        vector<Node> nodes(1);
        for (auto word : words) {
            insert(word, nodes);
        }
        string maxStr, currStr;
        solve(nodes, maxStr, currStr, 0);
        return maxStr;
    }
};