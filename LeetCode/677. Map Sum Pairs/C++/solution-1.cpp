class Trie {
private:
    struct Node {
        array<int, 26> children;
        bool isEnd = false;
        int count = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    unordered_map<string, int> keys;

public:
    void insert(string& key, int val) {
        int curr = 0;
        int sub = this->keys[key];
        for (char c : key) {
            if (this->nodes[curr].children[c - 'a'] == -1) {
                this->nodes[curr].children[c - 'a'] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[c - 'a'];
            this->nodes[curr].count += val - sub;
        }
        this->keys[key] = val;
        this->nodes[curr].isEnd = true;
    }
    int getSum(string& prefix) {
        int curr = 0;
        int sum = 0;
        for (char c : prefix) {
            if (this->nodes[curr].children[c - 'a'] == -1) {
                sum = 0;
                break;
            }

            curr = this->nodes[curr].children[c - 'a'];
            sum = this->nodes[curr].count;
        }
        return sum;
    }
};
class MapSum {
private:
    Trie* t = nullptr;

public:
    MapSum() { this->t = new Trie(); }

    void insert(string key, int val) { this->t->insert(key, val); }

    int sum(string prefix) { return this->t->getSum(prefix); }

    ~MapSum() { delete this->t; }
};

/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */