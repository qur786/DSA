class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long long, vector<long long>, greater<>> pq;
        int op = 0;
        for (int n : nums)
            pq.push(n);

        while (pq.top() < k) {
            auto l = pq.top();
            pq.pop();
            auto r = pq.top();
            pq.pop();

            pq.push(min(l, r) * 2 + max(l, r));
            op += 1;
        }

        return op;
    }
};