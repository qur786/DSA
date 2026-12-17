class Solution {
private:
    struct Node {
        array<int, 2> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num, int max) {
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
    int getMaxXor(int num, int max) {
        int curr = 0;
        int ans = 0;
        while (max >= 0) {
            int bit = (num >> max) & 1;
            if (this->nodes[curr].children[!bit] != -1) {
                curr = this->nodes[curr].children[!bit];
                ans = (ans << 1) | 1;
            } else {
                curr = this->nodes[curr].children[bit];
                ans = (ans << 1) | 0;
            }
            max -= 1;
        }

        return ans;
    }

public:
    int findMaximumXOR(vector<int>& nums) {
        int size = nums.size();
        int maxElement = *max_element(nums.begin(), nums.end());
        int highestBit = 0;
        while ((maxElement >> highestBit) > 1) highestBit += 1;
        int maxXor = 0;
        this -> insert(nums[0], highestBit);
        for (int i = 1; i < size; i++) {
            maxXor = max(maxXor, this -> getMaxXor(nums[i], highestBit));
            this->insert(nums[i], highestBit);
        }

        return maxXor;
    }
};