class Solution {
public:
    int kthSmallest(vector<vector<int>>& mat, int k) {
        priority_queue<long long> pq;
        vector<long long> sums = {0};

        for (auto& row : mat) {
            for (int sum : sums) {
                for (int n : row) {
                    pq.push(n + sum);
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