class MapSum {
    struct Node {
        array<int, 26> children;
        int val = 0;
        int endVal = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};

public:
    MapSum() {}

    void insert(string key, int val) {
        int curr = 0;
        vector<int> path;
        for (char c : key) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
            path.push_back(curr);
        }
        int diff = val - nodes[curr].endVal;
        for (int nodeIndex : path)
            nodes[nodeIndex].val += diff;
        nodes[curr].endVal = val;
    }

    int sum(string prefix) {
        int curr = 0;
        int sum = 0;
        for (char c : prefix) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1)
                return 0;
            curr = nodes[curr].children[index];
        }
        return nodes[curr].val;
    }
};

/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */