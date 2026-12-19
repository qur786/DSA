class MapSum {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        int val = 0;
        int sum = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};

public:
    MapSum() {}

    void insert(const string& key, int val) {
        vector<int> path;
        int curr = 0;
        for (char c : key) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
            path.push_back(curr);
        }
        int diff = val - nodes[curr].val;
        for (int nodeIndex : path)
            nodes[nodeIndex].sum += diff;
        nodes[curr].isEnd = true;
        nodes[curr].val = val;
    }

    int sum(const string& prefix) {
        int sum = 0;
        int curr = 0;
        for (char c : prefix) {
            int index = c - 'a';
            if (nodes[curr].children[index] == -1)
                return 0;
            curr = nodes[curr].children[index];
        }
        return nodes[curr].sum;
    }
};

/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */