class MapSum {
private:
    unordered_map<string, int> keyMap;

public:
    MapSum() {}

    void insert(string key, int val) { keyMap[key] = val; }

    int sum(string prefix) {
        int sum = 0;
        for (const auto& [key, val] : keyMap) {
            if (key.compare(0, prefix.size(), prefix) == 0)
                sum += val;
        }

        return sum;
    }
};

/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */