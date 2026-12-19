class Solution {
private:
    struct Node {
        array<int, 10> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    int getDivisor(int num) {
        int divisor = 1;
        while ((num / divisor) >= 10)
            divisor *= 10;
        return divisor;
    }
    void insert(int num) {
        int divisor = getDivisor(num);
        int curr = 0;
        while (divisor > 0) {
            int index = num / divisor;
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }

            curr = nodes[curr].children[index];
            num %= divisor;
            divisor /= 10;
        }
    }
    int search(int num) {
        int divisor = getDivisor(num);
        int curr = 0;
        int len = 0;
        while (divisor > 0) {
            int index = num / divisor;
            if (nodes[curr].children[index] == -1)
                return len;

            curr = nodes[curr].children[index];
            len += 1;
            num %= divisor;
            divisor /= 10;
        }
        return len;
    }

public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        int maxLen = 0;
        for (int n : arr1)
            insert(n);
        for (int n : arr2)
            maxLen = max(maxLen, search(n));

        return maxLen;
    }
};