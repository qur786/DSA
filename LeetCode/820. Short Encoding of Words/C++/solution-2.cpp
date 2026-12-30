class Solution {
private:
    struct Node {
        array<int, 26> children;
        bool hasChildren = false;
        int depth;
        Node(int depth) : depth(depth) { children.fill(-1); }
    };
    vector<Node> nodes{Node{0}};
    void insert(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            int next = nodes[curr].children[index];
            if (next == -1) {
                next = nodes.size();
                int depth = nodes[curr].depth + 1;
                nodes[curr].hasChildren = true;
                nodes[curr].children[index] = next;
                nodes.emplace_back(depth);
            }
            curr = next;
        }
    }

public:
    int minimumLengthEncoding(vector<string>& words) {
        for (string& word : words)
            insert(word);

        int len = 0;

        for (const auto& node : nodes)
            if (!node.hasChildren)
                len += node.depth + 1;

        return len;
    }
};