class Solution {
private:
    struct Node {
        unordered_map<int, int> next;
        int count = 0;
    };
    vector<Node> nodes{1};
    void insert(string& s) {
        int curr = 0;
        int size = s.size();
        for (int i = 0; i < size; i++) {
            int l = s[i] - 'a';
            int r = s[size - 1 - i] - 'a';
            int index = l * 26 + r;
            if (!nodes[curr].next.count(index)) {
                nodes[curr].next[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[index];
        }
        nodes[curr].count += 1;
    }
    long long search(string& s) {
        int curr = 0;
        int size = s.size();
        long long count = 0;
        for (int i = 0; i < size; i++) {
            int l = s[i] - 'a';
            int r = s[size - 1 - i] - 'a';
            int index = l * 26 + r;
            if (!nodes[curr].next.count(index))
                break;
            curr = nodes[curr].next[index];
            count += nodes[curr].count;
        }
        return count;
    }

public:
    long long countPrefixSuffixPairs(vector<string>& words) {
        long long count = 0;

        for (string& word : words) {
            count += search(word);
            insert(word);
        }

        return count;
    }
};