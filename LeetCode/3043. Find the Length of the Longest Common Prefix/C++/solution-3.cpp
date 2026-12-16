class Solution {
private:
    struct Node {
        array<int, 10> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    int getDivisor(int n) {
        int divisor = 1;

        while (n / divisor >= 10) {
            divisor *= 10;
        }

        return divisor;
    }
    void insert(int n) {
        int divisor = getDivisor(n);
        int curr = 0;
        while (divisor > 0) {
            int index = n / divisor;

            if (this->nodes[curr].children[index] == -1) {
                this->nodes[curr].children[index] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[index];
            n %= divisor;
            divisor /= 10;
        }
    }
    int search(int n) {
        int divisor = getDivisor(n);
        int curr = 0;
        int len = 0;
        while (divisor > 0) {
            int index = n / divisor;
            if (this->nodes[curr].children[index] == -1)
                break;
            curr = this->nodes[curr].children[index];
            len += 1;
            n %= divisor;
            divisor /= 10;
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