class Solution {
private:
    struct Node {
        array<int, 10> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int n) {
        string s = to_string(n);
        int curr = 0;
        for (char c : s) {
            int index = c - '0';

            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
        }
    }
    int search(int n) {
        string s = to_string(n);
        int curr = 0;
        int len = 0;
        for (char c : s) {
            int index = c - '0';
            if (this->nodes[curr].children[index] == -1)
                break;
            curr = this->nodes[curr].children[index];
            len += 1;
        }
        return len;
    }

public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        int maxLen = 0;
        for (int n : arr1)
            this->insert(n);
        for (int n : arr2)
            maxLen = max(maxLen, this->search(n));
        return maxLen;
    }
};