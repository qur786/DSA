class Solution {
private:
    struct Node {
        array<int, 2> next;
        int count = 0;
        Node() { next.fill(-1); }
    };
    vector<Node> nodes{1};
    void insert(int num, int HIGH) {
        int curr = 0;
        while (HIGH >= 0) {
            int bit = (num >> HIGH) & 1;
            if (nodes[curr].next[bit] == -1) {
                nodes[curr].next[bit] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].next[bit];
            nodes[curr].count += 1;
            HIGH -= 1;
        }
    }
    int getCountXor(int num, int HIGH, int limit) {
        int curr = 0;
        int count = 0;
        while (HIGH >= 0 && curr != -1) {
            int bit = (num >> HIGH) & 1;
            int limitBit = (limit >> HIGH) & 1;
            int opposite = nodes[curr].next[!bit];
            int same = nodes[curr].next[bit];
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
        int maxElement = max(high + 1, *max_element(nums.begin(), nums.end()));
        int HIGH = 0;
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        int count = 0;

        for (int i = 0; i < nums.size(); i++) {
            count += getCountXor(nums[i], HIGH, high + 1) -
                     getCountXor(nums[i], HIGH, low);
            insert(nums[i], HIGH);
        }

        return count;
    }
};