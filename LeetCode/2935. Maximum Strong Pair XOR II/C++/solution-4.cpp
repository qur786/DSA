class Solution {
private:
    struct Node {
        array<int, 2> children;
        int count = 0;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            if (nodes[curr].children[bit] == -1) {
                nodes[curr].children[bit] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[bit];
            nodes[curr].count += 1;
            HIGH -= 1;
        }
    }
    int getMaxXor(int num, int HIGH) {
        int curr = 0;
        int ans = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            ans <<= 1;
            int opposite = nodes[curr].children[!bit];
            if (opposite != -1 && nodes[opposite].count > 0) {
                curr = opposite;
                ans |= 1;
            } else
                curr = nodes[curr].children[bit];
            HIGH -= 1;
        }

        return ans;
    }
    void erase(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            curr = nodes[curr].children[bit];
            nodes[curr].count -= 1;
            HIGH -= 1;
        }
    }

public:
    int maximumStrongPairXor(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int size = nums.size();
        int maxElement = nums.back();
        int HIGH = 0;
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        int left = 0;
        int maxXor = 0;

        for (int right = 0; right < size; right++) {
            insert(nums[right], HIGH);
            while (nums[left] * 2 < nums[right]) {
                erase(nums[left], HIGH);
                left += 1;
            }
            maxXor = max(maxXor, getMaxXor(nums[right], HIGH));
        }

        return maxXor;
    }
};