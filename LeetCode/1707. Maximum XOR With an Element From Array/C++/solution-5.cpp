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
            } else
                curr = nodes[curr].children[bit];
            HIGH -= 1;
        }

        return ans;
    }

    int findMaximumXOR(vector<int>& nums) {
        int HIGH = 0, maxXor = 0, size = nums.size();
        int maxElement = *max_element(nums.begin(), nums.end());
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;
        insert(nums[0], HIGH);
        for (int i = 1; i < size; i++) {
            maxXor = max(maxXor, getMaxXor(nums[i], HIGH));
            insert(nums[i], HIGH);
        }

        return maxXor;
    }

public:
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        sort(nums.begin(), nums.end());
        int queryCount = queries.size();
        vector<int> answer(queryCount, -1);
        vector<int> indices(queryCount);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return queries[a][1] < queries[b][1]; });
        int maxElement = nums.back();
        int HIGH = 0, size = nums.size();
        maxElement =
            max(maxElement, (*max_element(queries.begin(), queries.end()))[0]);
        while ((maxElement >> HIGH) > 1)
            HIGH += 1;

        int i = 0;
        for (int j = 0; j < queryCount; j++) {
            int val = queries[indices[j]][0];
            int limit = queries[indices[j]][1];
            while (i < size && nums[i] <= limit) {
                insert(nums[i], HIGH);
                i += 1;
            }
            if (i > 0)
                answer[indices[j]] = getMaxXor(val, HIGH);
        }

        return answer;
    }
};