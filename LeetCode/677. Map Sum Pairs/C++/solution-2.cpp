class MapSum {
private:
    struct Node {
        array<int, 26> children;
        int value = 0; // value stored in the last char
        int sum = 0;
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
            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
            path.push_back(curr);
        }

        int delta = val - this->nodes[curr].value;

        for (int nodeIndex : path)
            this->nodes[nodeIndex].sum += delta;

        this->nodes[curr].value = val;
    }

    int sum(string prefix) {
        int curr = 0;
        for (char c : prefix) {
            int index = c - 'a';
            if (this->nodes[curr].children[index] == -1)
                return 0;

            curr = this->nodes[curr].children[index];
        }
        return this->nodes[curr].sum;
    }
};

/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */