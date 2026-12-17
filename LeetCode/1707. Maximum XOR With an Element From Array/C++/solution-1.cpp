class Solution {
private:
    struct Node {
        array<int, 2> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    int HIGH = 30;
    void insert(int num) {
        int curr = 0;
        int high = HIGH;
        while (high >= 0) {
            int bit = (num >> high) & 1;
            if (this->nodes[curr].children[bit] == -1) {
                this->nodes[curr].children[bit] = this->nodes.size();
                this->nodes.emplace_back();
            }
            curr = this->nodes[curr].children[bit];
            high -= 1;
        }
    }
    int getMaxXor(int num) {
        int curr = 0;
        int ans = 0;
        int high = HIGH;
        while (high >= 0) {
            int bit = (num >> high) & 1;
            ans <<= 1;
            if (this->nodes[curr].children[!bit] != -1) {
                curr = this->nodes[curr].children[!bit];
                ans |= 1;
            } else {
                curr = this->nodes[curr].children[bit];
            }
            high -= 1;
        }

        return ans;
    }

public:
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        auto [minIt, maxIt] = minmax_element(nums.begin(), nums.end());
        int minElement = *minIt;
        int maxElement = *maxIt;
        int size = nums.size();
        sort(nums.begin(), nums.end());
        int querySize = queries.size();
        vector<int> indices(querySize);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](auto& a, auto& b) { return queries[a][1] < queries[b][1]; });

        vector<int> answer(querySize, -1);

        int i = 0;
        for (int j = 0; j < querySize; j++) {
            while (i < size && nums[i] <= queries[indices[j]][1]) {
                this->insert(nums[i]);
                i += 1;
            }

            if (i == 0)
                continue;
            answer[indices[j]] = this->getMaxXor(queries[indices[j]][0]);
        }

        return answer;
    }
};