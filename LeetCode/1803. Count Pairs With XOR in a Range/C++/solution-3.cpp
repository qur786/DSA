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
    int getXorCount(int num, int HIGH, int limit) {
        int curr = 0;
        int count = 0;
        while (HIGH >= 0 && curr != -1) {
            int bit = (num >> HIGH) & 1;
            int limitBit = (limit >> HIGH) & 1;
            int same = nodes[curr].children[bit];
            int opposite = nodes[curr].children[!bit];

            if (limitBit == 0) {
                curr = same;
            } else {
                if (same != -1)
                    count += nodes[same].count;
                curr = opposite;
            }

            HIGH -= 1;
        }

        return count;
    }

public:
    int countPairs(vector<int>& nums, int low, int high) {
        int size = nums.size();
        int count = 0;
        int maxElement = *max_element(nums.begin(), nums.end());
        maxElement = max(maxElement, high + 1);
        int HIGH = 0;
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        insert(nums[0], HIGH);
        for (int i = 1; i < size; i++) {
            count += getXorCount(nums[i], HIGH, high + 1) -
                     getXorCount(nums[i], HIGH, low);
            insert(nums[i], HIGH);
        }

        return count;
    }
};