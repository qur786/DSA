class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2,
                                       int k) {
        int rows = nums1.size(), cols = nums2.size();
        priority_queue<tuple<long long, int, int>,
                       vector<tuple<long long, int, int>>, greater<>>
            pq;
        vector<vector<int>> answer;
        int n = 1;
        int rowLimit = min(rows, k);

        for (int i = 0; i < rowLimit; i++)
            pq.emplace(nums1[i] + nums2[0], i, 1);

        while (n <= k) {
            auto [sum, row, col] = pq.top();
            pq.pop();
            answer.push_back({nums1[row], nums2[col - 1]});

            if (col < cols) {
                pq.emplace(nums1[row] + nums2[col], row, col + 1);
            }
            n += 1;
        }

        return answer;
    }
};