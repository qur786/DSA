class Solution {
private:
    struct Node {
        int count = 0;
        unordered_map<int, int> children;
    };
    vector<Node> nodes{1};
    static int getEdgeId(char a, char b) { return (a - 'a') * 26 + b - 'a'; }
    void insert(const string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = 0; i < size; i++) {
            int edgeId = getEdgeId(s[i], s[size - 1 - i]);
            auto it = nodes[curr].children.find(edgeId);
            if (it == nodes[curr].children.end()) {
                int next = nodes.size();
                nodes.emplace_back();
                nodes[curr].children[edgeId] = next;
                curr = next;
            } else
                curr = it->second;
        }
        nodes[curr].count += 1;
    }
    long long search(string& s) {
        int curr = 0;
        int size = s.size();
        long long count = 0;
        for (int i = 0; i < size; i++) {
            int edgeId = getEdgeId(s[i], s[size - 1 - i]);
            auto it = nodes[curr].children.find(edgeId);
            if (it == nodes[curr].children.end())
                break;
            curr = it->second;
            count += nodes[curr].count;
        }
        return count;
    }

public:
    long long countPrefixSuffixPairs(vector<string>& words) {
        long long count = 0;
        for (auto& word : words) {
            count += search(word);
            insert(word);
        }

        return count;
    }
};