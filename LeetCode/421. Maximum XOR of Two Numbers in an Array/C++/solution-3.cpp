class Solution {
private:
    struct Node {
        array<int, 2> children;
        Node() { children.fill(-1); }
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
            HIGH -= 1;
        }
    }
    int getMaxXor(int num, int HIGH) {
        int curr = 0;
        int ans = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            ans <<= 1;
            if (nodes[curr].children[!bit] != -1) {
                curr = nodes[curr].children[!bit];
                ans |= 1;
            } else {
                curr = nodes[curr].children[bit];
            }

            HIGH -= 1;
        }

        return ans;
    }

public:
    int findMaximumXOR(vector<int>& nums) {
        int size = nums.size();
        int maxVal = 0;
        int maxElement = *max_element(nums.begin(), nums.end());
        int HIGH = 0;
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        insert(nums[0], HIGH);

        for (int i = 1; i < size; i++) {
            maxVal = max(maxVal, getMaxXor(nums[i], HIGH));
            insert(nums[i], HIGH);
        }

        return maxVal;
    }
};