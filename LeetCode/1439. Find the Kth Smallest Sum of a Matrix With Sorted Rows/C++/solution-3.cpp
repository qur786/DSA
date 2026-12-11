class Solution {
public:
    int kthSmallest(vector<vector<int>>& mat, int k) {
        vector<long long> sums = {0};
        sums.reserve(k);
        priority_queue<long long> pq;

        for (auto row : mat) {
            for (auto sum : sums) {
                for (auto val : row) {
                    pq.emplace(val + sum);
                    if (pq.size() > k)
                        pq.pop();
                }
            }

            sums.clear();
            while (!pq.empty()) {
                sums.push_back(pq.top());
                pq.pop();
            }
        }

        return sums[0];
    }
};