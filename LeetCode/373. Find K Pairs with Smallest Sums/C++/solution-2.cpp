class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2,
                                       int k) {
        int rows = nums1.size(), cols = nums2.size();
        vector<vector<int>> answer;
        priority_queue<tuple<long long, int, int>,
                       vector<tuple<long long, int, int>>, greater<>>
            pq;

        int rowLimit = min(rows, k);
        for (int i = 0; i < rowLimit; i++)
            pq.emplace((long long)nums1[i] + (long long)nums2[0], i, 0);

        while (!pq.empty() && k > 0) {
            auto [sum, row, col] = pq.top();
            pq.pop();

            answer.push_back({nums1[row], nums2[col]});

            if (col + 1 < cols) {
                pq.emplace((long long)(nums1[row] + nums2[col + 1]), row,
                           col + 1);
            }
            k -= 1;
        }

        return answer;
    }
};