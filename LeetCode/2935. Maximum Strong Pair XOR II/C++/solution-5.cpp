class Solution {
private:
    struct Node {
        array<int, 2> children;
        int count = 0;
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
            if (nodes[curr].children[bit] == -1)
                return;
            curr = nodes[curr].children[bit];
            if (nodes[curr].count <= 0)
                return;
            nodes[curr].count -= 1;
            HIGH -= 1;
        }
    }

public:
    int maximumStrongPairXor(vector<int>& nums) {
        int HIGH = 0, maxXor = 0, size = nums.size();
        sort(nums.begin(), nums.end());
        int maxElement = nums.back();
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        int left = 0;
        for (int right = 0; right < size; right++) {
            insert(nums[right], HIGH);

            while ((long long)nums[right] > 2LL * (long long)nums[left]) {
                erase(nums[left], HIGH);
                left += 1;
            }

            maxXor = max(maxXor, getMaxXor(nums[right], HIGH));
        }

        return maxXor;
    }
};