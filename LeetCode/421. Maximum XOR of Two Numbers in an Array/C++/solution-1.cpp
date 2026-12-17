class Solution {
private:
    struct Node {
        array<int, 2> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num) {
        int max = 30;
        int curr = 0;
        while (max >= 0) {
            int bit = (num >> max) & 1;
            if (this->nodes[curr].children[bit] == -1) {
                this->nodes[curr].children[bit] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[bit];
            max -= 1;
        }
    }
    int getMaxXor(int num) {
        int max = 30;
        int curr = 0;
        int ans = 0;
        while (max >= 0) {
            int bit = (num >> max) & 1;
            if (this->nodes[curr].children[!bit] != -1) {
                ans = (ans << 1) | !bit;
                curr = this->nodes[curr].children[!bit];
            } else {
                ans = (ans << 1) | bit;
                curr = this->nodes[curr].children[bit];
            }

            max -= 1;
        }

        return ans;
    }

public:
    int findMaximumXOR(vector<int>& nums) {
        int maxXor = INT_MIN;
        for (int num : nums)
            this->insert(num);
        for (int num : nums) {
            int val = this->getMaxXor(num);
            maxXor = max(maxXor, num ^ val);
        }

        return maxXor;
    }
};