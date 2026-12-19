class Solution {
private:
    struct Node {
        array<int, 2> children;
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
            } else
                curr = nodes[curr].children[bit];
            HIGH -= 1;
        }

        return ans;
    }

public:
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        int HIGH = 0;
        int qCount = queries.size();
        vector<int> indices(qCount);
        vector<int> answer(qCount, -1);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return queries[a][1] < queries[b][1]; });
        sort(nums.begin(), nums.end());
        int maxElement = nums.back();
        auto & vec = *max_element(queries.begin(), queries.end());
        maxElement = max(maxElement, vec[0]);
        int size = nums.size();
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        int j = 0;
        for (int i = 0; i < qCount; i++) {
            int num = queries[indices[i]][0];
            int limit = queries[indices[i]][1];
            while (j < size && nums[j] <= limit) {
                insert(nums[j], HIGH);
                j += 1;
            }
            if (j > 0)
                answer[indices[i]] = getMaxXor(num, HIGH);
        }

        return answer;
    }
};