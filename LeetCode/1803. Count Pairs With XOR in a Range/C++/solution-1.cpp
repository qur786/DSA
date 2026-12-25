class Solution {
private:
    struct Node {
        array<int, 2> children;
        int end = 0;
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
        nodes[curr].end += 1;
    }
    void getMaxXor(int num, int& count, int ans, int HIGH, int curr, int low,
                   int high) {
        if (HIGH < 0) {
            if (ans >= low && ans <= high)
                count += nodes[curr].end;
            return;
        }
        ans <<= 1;
        int bit = (num >> HIGH) & 1;
        int opposite = nodes[curr].children[!bit];
        int index = nodes[curr].children[bit];
        if (index != -1)
            getMaxXor(num, count, ans, HIGH - 1, index, low, high);
        if (opposite != -1) {
            ans |= 1;
            getMaxXor(num, count, ans, HIGH - 1, opposite, low, high);
        }
    }

public:
    int countPairs(vector<int>& nums, int low, int high) {
        int size = nums.size();
        int count = 0, ans = 0;
        int maxElement = *max_element(nums.begin(), nums.end());
        int HIGH = 0;
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        insert(nums[0], HIGH);
        for (int i = 1; i < size; i++) {
            getMaxXor(nums[i], count, ans, HIGH, 0, low, high);
            insert(nums[i], HIGH);
        }

        return count;
    }
};