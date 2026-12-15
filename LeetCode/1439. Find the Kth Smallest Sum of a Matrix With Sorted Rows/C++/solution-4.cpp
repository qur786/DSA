class Solution {
public:
    int kthSmallest(vector<vector<int>>& mat, int k) {
        priority_queue<long long> pq;
        vector<long long> sums = {0LL};
        sums.reserve(k);

        for (auto& row : mat) {
            for (auto& sum : sums) {
                for (auto& val : row) {
                    pq.push(sum + val);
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