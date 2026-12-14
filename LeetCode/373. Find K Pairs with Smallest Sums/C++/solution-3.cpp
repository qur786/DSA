class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2,
                                       int k) {
        vector<vector<int>> answer;
        int rows = nums1.size(), cols = nums2.size();
        int rowLimit = min(rows, k);
        priority_queue<tuple<long long, int, int>,
                       vector<tuple<long long, int, int>>, greater<>>
            pq;

        for (int i = 0; i < rowLimit; i++)
            pq.emplace((long long)nums1[i] + (long long)nums2[0], i, 1);

        while (!pq.empty() && k > 0) {
            auto [val, row, col] = pq.top();
            pq.pop();
            k -= 1;
            answer.push_back({nums1[row], nums2[col - 1]});

            if (col < cols)
                pq.emplace(nums1[row] + nums2[col], row, col + 1);
        }

        return answer;
    }
};