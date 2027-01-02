class Solution {
private:
    struct Node {
        array<int, 26> next;
        bool hasChildren = false;
        int depth;
        Node(int depth) : depth(depth) { next.fill(-1); }
    };
    vector<Node> nodes{Node{0}};
    void insert(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = size - 1; i >= 0; i--) {
            int index = s[i] - 'a';
            if (nodes[curr].next[index] == -1) {
                nodes[curr].next[index] = nodes.size();
                nodes[curr].hasChildren = true;
                int depth = nodes[curr].depth + 1;
                nodes.emplace_back(depth);
            }
            curr = nodes[curr].next[index];
        }
    }

public:
    int minimumLengthEncoding(vector<string>& words) {
        int len = 0;
        for (string& s : words)
            insert(s);

        for (auto& node : nodes)
            len += node.hasChildren ? 0 : (node.depth + 1);

        return len;
    }
};